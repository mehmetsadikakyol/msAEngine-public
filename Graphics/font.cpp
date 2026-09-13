#include "font.h"
#include "shaderDB.h"
#include "renderer.h"
#include "../Util/fileManager.h"


//--------------------------------------------------------------------------------------
// font constructor
//--------------------------------------------------------------------------------------
font::font()
{
}
//--------------------------------------------------------------------------------------
// inline nextp method
//--------------------------------------------------------------------------------------
static inline int
	nextp2(int x)
{
	int val = 1;
	while(val < x) val <<= 1;
	return val;
}
//--------------------------------------------------------------------------------------
// Every Unicode codepoint the glyph atlas needs to load, beyond the original ASCII
// 0-127 range: Latin-1 Supplement/Latin Extended-A accented letters (French, German,
// Italian, Spanish, Portuguese, Turkish) and the Cyrillic alphabet (Russian).
//--------------------------------------------------------------------------------------
static std::vector<int> getLocalizedCodepoints()
{
	std::vector<int> codepoints;

	for (int cp = 0; cp < 128; cp++)
		codepoints.push_back(cp);

	// Latin-1 Supplement: inverted question/exclamation marks (Spanish) plus the full
	// accented-letter block (French/German/Italian/Spanish/Portuguese).
	for (int cp = 0xA1; cp <= 0xFF; cp++)
		codepoints.push_back(cp);

	// Latin Extended-A: French Oe ligature, Turkish's dotted/dotless I and soft G,
	// Turkish S-cedilla, and capital Y-diaeresis.
	int latinExtendedA[] = { 0x0152, 0x0153, 0x015E, 0x015F, 0x011E, 0x011F, 0x0130, 0x0131, 0x0178 };
	for (int cp : latinExtendedA)
		codepoints.push_back(cp);

	// Cyrillic: Ё/ё sit outside the main contiguous block, everything else (А-я) is
	// one contiguous range.
	codepoints.push_back(0x0401);
	codepoints.push_back(0x0451);
	for (int cp = 0x0410; cp <= 0x044F; cp++)
		codepoints.push_back(cp);

	return codepoints;
}
//--------------------------------------------------------------------------------------
// Decodes one UTF-8 codepoint starting at byte index i, advances i past it. Every
// codepoint this engine needs to render (ASCII, Latin-1 Supplement, Latin Extended-A,
// Cyrillic) is at most U+044F, which UTF-8 always encodes in 1 or 2 bytes - so only
// those two forms need handling here.
//--------------------------------------------------------------------------------------
static int decodeUtf8Codepoint(const std::string& msg, size_t& i)
{
	unsigned char b0 = (unsigned char)msg[i];

	if (b0 < 0x80)
	{
		i += 1;
		return b0;
	}

	if ((b0 & 0xE0) == 0xC0 && i + 1 < msg.size())
	{
		unsigned char b1 = (unsigned char)msg[i + 1];
		i += 2;
		return ((b0 & 0x1F) << 6) | (b1 & 0x3F);
	}

	// Unsupported (3/4-byte) sequence - skip the lead byte rather than misreading it
	// as a Latin-1 codepoint.
	i += 1;
	return '?';
}
//--------------------------------------------------------------------------------------
// Looks up a glyph by codepoint, falling back to '?' for anything the atlas doesn't
// have loaded (e.g. a codepoint outside the curated localized set).
//--------------------------------------------------------------------------------------
static const glyph_t& lookupGlyph(font_t* f, int codepoint)
{
	auto it = f->glyphs.find(codepoint);
	if (it != f->glyphs.end())
		return it->second;

	static const glyph_t empty = {};
	auto fallback = f->glyphs.find('?');
	if (fallback != f->glyphs.end())
		return fallback->second;

	return empty;
}
//--------------------------------------------------------------------------------------
// load font and create opengl resources
//--------------------------------------------------------------------------------------
font_t* font::load_font(const char* path, int point_size, int dpi)
{
	FT_Library library;
	FT_Face face;
	int i, j;
	font_t* font;

	std::vector<int> codepoints = getLocalizedCodepoints();

	if(FT_Init_FreeType(&library)) {
		LOGE("Error loading Freetype library\n");
		return NULL;
	}

	int len;
	unsigned char* fileBuffer = fileManager::GetFileBuffer(path, &len);


	if (FT_New_Memory_Face( library,
                            fileBuffer,    /* first byte in memory */
                            len,      /* size in bytes        */
                            0,         /* face_index           */
                            &face ))
	{
		LOGE("Error loading font %s\n", path);
		return NULL;
	}




	/*if (FT_New_Face(library, path,0,&face)) {
		LOGE("Error loading font %s\n", path);
		return NULL;
	}
	*/
	//FT_Select_Charmap(face , FT_ENCODING_BIG5);

	if(FT_Set_Char_Size ( face, point_size * 64, point_size * 64, dpi, dpi)) {
		LOGE("Error initializing character parameters\n");
		return NULL;
	}

	font = new font_t();
	font->initialized = 0;

	glGenTextures(1, &(font->font_texture));

	/*Let each glyph reside in a fixed-size section of the font texture */
	int segment_size_x = 0, segment_size_y = 0;
	int num_segments_x = 16;
	int num_segments_y = (int)((codepoints.size() + num_segments_x - 1) / num_segments_x);

	FT_GlyphSlot slot;
	FT_Bitmap bmp;
	int glyph_width, glyph_height;

	/*First calculate the max width and height of a character in a passed font*/
	for (size_t idx = 0; idx < codepoints.size(); idx++) {
		if(FT_Load_Char(face, codepoints[idx], FT_LOAD_RENDER)) {
			LOGE("FT_Load_Char failed\n");
			delete font;
			return NULL;
		}

		slot = face->glyph;
		bmp = slot->bitmap;

		glyph_width = bmp.width;
		glyph_height = bmp.rows;

		if (glyph_width > segment_size_x) {
			segment_size_x = glyph_width;
		}

		if (glyph_height > segment_size_y) {
			segment_size_y = glyph_height;
		}
	}

 	int font_tex_width = nextp2(num_segments_x * segment_size_x);
	int font_tex_height = nextp2(num_segments_y * segment_size_y);

	int bitmap_offset_x = 0, bitmap_offset_y = 0;

	GLubyte* font_texture_data = (GLubyte*) malloc(sizeof(GLubyte) * 2 * font_tex_width * font_tex_height);
	memset((void*)font_texture_data, 0, sizeof(GLubyte) * 2 * font_tex_width * font_tex_height);

	if (!font_texture_data) {
		LOGE( "Failed to allocate memory for font texture\n");
		delete font;
		return NULL;
	}

	float originy = 0.0f;
	if(FT_Load_Char(face, 95, FT_LOAD_RENDER)) {
			LOGE("FT_Load_Char failed\n");
			delete font;
			return NULL;
		}
	originy = slot->bitmap_top;

	/* Fill font texture bitmap with individual bmp data and record appropriate size,
	texture coordinates and offsets for every glyph */
	for (size_t idx = 0; idx < codepoints.size(); idx++) {

		int c = codepoints[idx];

		if(FT_Load_Char(face, c, FT_LOAD_RENDER)) {
			LOGE("FT_Load_Char failed\n");
			delete font;
			return NULL;
		}

		slot = face->glyph;
		bmp = slot->bitmap;

		glyph_width = nextp2(bmp.width);
		glyph_height = nextp2(bmp.rows);

		div_t temp = div((int)idx, num_segments_x);

		bitmap_offset_x = segment_size_x * temp.rem;
		bitmap_offset_y = segment_size_y * temp.quot;

		for (j = 0; j < glyph_height; j++) {
			for (i = 0; i < glyph_width; i++) {
				font_texture_data[2 * ((bitmap_offset_x + i) + (j + bitmap_offset_y) * font_tex_width) + 0] =
					font_texture_data[2 * ((bitmap_offset_x + i) + (j + bitmap_offset_y) * font_tex_width) + 1] =
					(i >= bmp.width || j >= bmp.rows)? 0 : bmp.buffer[i + bmp.width * j];
			}
		}

		glyph_t glyph;
		glyph.advance = (float)(slot->advance.x >> 6);
		glyph.tex_x1 = (float)bitmap_offset_x / (float) font_tex_width;
		glyph.tex_x2 = (float)(bitmap_offset_x + bmp.width) / (float)font_tex_width;
		glyph.tex_y1 = (float)bitmap_offset_y / (float) font_tex_height;
		glyph.tex_y2 = (float)(bitmap_offset_y + bmp.rows) / (float)font_tex_height;
		glyph.width = bmp.width;
		glyph.height = bmp.rows;
		glyph.offset_x = (float)slot->bitmap_left;
		glyph.offset_y =  mFontSize * 0.75 - (float)slot->bitmap_top;

		font->glyphs[c] = glyph;

	}

	glBindTexture(GL_TEXTURE_2D, font->font_texture);
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_LUMINANCE_ALPHA, font_tex_width, font_tex_height, 0, GL_LUMINANCE_ALPHA , GL_UNSIGNED_BYTE, font_texture_data);

	int err = glGetError();

	free(font_texture_data);

	FT_Done_Face(face);
	FT_Done_FreeType(library);

	if (err != 0) {
		LOGE( "GL Error 0x%x", err);
		delete font;
		return NULL;
	}

	font->initialized = 1;
	for (auto& entry : font->glyphs)
	{
		glyph_t& glyph = entry.second;
		glyph.advance /= renderer::getInstance()->mDensity;
		glyph.width /= renderer::getInstance()->mDensity;
		glyph.height /= renderer::getInstance()->mDensity;

		glyph.offset_x /= renderer::getInstance()->mDensity;
		glyph.offset_y /= renderer::getInstance()->mDensity;
	}

	return font;
}
//--------------------------------------------------------------------------------------
// measures the given text width and height
//--------------------------------------------------------------------------------------
void font::getTextSize(std::string msg, float* width, float* height)
{
	if (width)
	{
		/* Width of a text rectangle is a sum advances for every glyph in a string */
		*width = 0.0f;

		for (size_t i = 0; i < msg.size(); ) {
			int c = decodeUtf8Codepoint(msg, i);
			*width += lookupGlyph(mFont, c).advance;
		}
	}

	if (height)
	{
		/* Height of a text rectangle is a high of a tallest glyph in a string */
		*height = 0.0f;

		for (size_t i = 0; i < msg.size(); )
		{
			int c = decodeUtf8Codepoint(msg, i);
			const glyph_t& glyph = lookupGlyph(mFont, c);

			if (*height < glyph.height + glyph.offset_y) {
				*height = glyph.height + glyph.offset_y;
			}
		}
	}
}
//--------------------------------------------------------------------------------------
// load font method
//--------------------------------------------------------------------------------------
void font::load(const char* fontPath, int size) 
{
	int surface_width = renderer::getInstance()->mWidth;
	int surface_height = renderer::getInstance()->mHeight;

	mVertices =  new GLfloat[30];


	mProgram = shaderDB::createProgram(shaders::mVertexShaderSurface, shaders::mFragmentShaderColoredFont, 2)->mProgramId;

	if (mProgram == 0) 
	{    
		LOGE("cant load shader:\n");
		return;   
	}   

	mProgramObject = shaderDB::getProgramById(mProgram);

	uColor  = glGetUniformLocation(mProgram, "uColor");
	uReserved1 = glGetUniformLocation(mProgram, "reserved1");

	/* We are going to load MyriadPro-Bold as it looks a little better and scale it to
	fit out bubble nicely. */
	int dpi = 64;
	mFontSize = size;

	mFont = load_font(fontPath, mFontSize, dpi);
	if (!mFont) 
	{
		return;
	}
}

//--------------------------------------------------------------------------------------
// renders multiple line text
//--------------------------------------------------------------------------------------
void font::render(std::vector<std::string> Texts, std::vector<float> lineOffsets, float x, float y, float red, float green, float blue, float alpha, bool enabledOnPause)
{
	for (int i = 0; i < Texts.size(); i++)
	{
		render(Texts[i], x + lineOffsets[i], y, red, green, blue, alpha, enabledOnPause);
        y += ((float)mFontSize / renderer::getInstance()->mDensity);
	}
}

//--------------------------------------------------------------------------------------
// renders single line text
//--------------------------------------------------------------------------------------
void font::render(std::string msg, float x, float y, float red, float green, float blue, float alpha, bool enabledOnPause)
{
	float pen_x = 0.0f;

	if (!mFont) {
		LOGE( "Font must not be null\n");
		return;
	}

	if (!mFont->initialized) {
		LOGE("Font has not been loaded\n");
		return;
	}


	glUseProgram(mProgram);     
	glUtil::checkGlError("glUseProgram"); 

	if (enabledOnPause)
		glUniform1f(mProgramObject->mScreenFactorUniform, 1.0f);
	else
		glUniform1f(mProgramObject->mScreenFactorUniform, shaderDB::getScreenFactor());


	glUniform1f(uReserved1, 0.0f);

	glUniform4f(uColor, red, green, blue, alpha);

	glDisable( GL_DEPTH_TEST );

	glActiveTexture(GL_TEXTURE0); 
	glBindTexture(GL_TEXTURE_2D, mFont->font_texture); 

	glEnable(GL_BLEND);  
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);



	int ScreenX = renderer::getInstance()->mWidth;
	int ScreenY = renderer::getInstance()->mHeight;

	for (size_t i = 0; i < msg.size(); )
	{
		int c = decodeUtf8Codepoint(msg, i);
		const glyph_t& glyph = lookupGlyph(mFont, c);

		float   U=glyph.tex_x1;
		float   V=glyph.tex_y1;
		float   U1=glyph.tex_x2;
		float   V1=glyph.tex_y2;


		float left = ((float)x + pen_x + glyph.offset_x) / (float)ScreenX;
		float top = ((float)y + glyph.offset_y ) / (float)ScreenY;
		float mWidth = ((float)glyph.width) / (float)ScreenX;
		float mHeight = ((float)glyph.height) / (float)ScreenY;
		float depth = 1.0f;
		mVertices[0] =  left + mWidth;
		mVertices[1] =  top;
		mVertices[2] =  depth;
		mVertices[3] =  U1;
		mVertices[4] =  V;

		mVertices[5] =  left;
		mVertices[6] =  top;
		mVertices[7] =  depth;
		mVertices[8] =  U;
		mVertices[9] =  V;

		mVertices[10] =  left;
		mVertices[11] =  top + mHeight;
		mVertices[12] =  depth;
		mVertices[13] =  U;
		mVertices[14] =  V1;

		mVertices[15] =  left;
		mVertices[16] =  top + mHeight;
		mVertices[17] =  depth;
		mVertices[18] =  U;
		mVertices[19] =  V1;

		mVertices[20] =  left + mWidth;
		mVertices[21] =  top + mHeight;
		mVertices[22] =  depth;
		mVertices[23] =  U1;
		mVertices[24] =  V1;

		mVertices[25] =  left + mWidth;
		mVertices[26] =  top;
		mVertices[27] =  depth;
		mVertices[28] =  U1;
		mVertices[29] =  V;



		glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, &(mVertices[0]));
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maPositionHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");


		glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mVertices[3]));
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maTextureHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");


		glDrawArrays(GL_TRIANGLES, 0, 6);   
		glUtil::checkGlError("glDrawArrays");

		/* Assume we are only working with typewriter fonts */
		pen_x += glyph.advance;
	}

	glEnable(GL_DEPTH_TEST);

	if (enabledOnPause)
		glUniform1f(mProgramObject->mScreenFactorUniform, shaderDB::getScreenFactor());
}


