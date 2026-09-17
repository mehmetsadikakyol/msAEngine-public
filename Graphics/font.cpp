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
// The exact set of CJK codepoints the translated Simplified/Traditional Chinese string
// table actually uses (see localization.cpp) - baking the full ~20,000-glyph CJK
// Unified Ideographs block into the atlas would be impractical on mobile, so instead
// this mirrors the same "only what's actually used" subsetting already done for the
// bundled notosanssc_bold.ttf/notosanstc_bold.ttf font files themselves.
//--------------------------------------------------------------------------------------
static const int kChineseSimplifiedCodepoints[] = {
	0x3002, 0x4E00, 0x4E0A, 0x4E0B, 0x4E0D, 0x4E0E, 0x4E16, 0x4E2A, 0x4E2D, 0x4E3B, 0x4E70, 0x4E86,
	0x4E9B, 0x4EBA, 0x4ECA, 0x4ED6, 0x4EE5, 0x4EFB, 0x4F4F, 0x4F53, 0x4F55, 0x4F59, 0x4F60, 0x4F73,
	0x4FA7, 0x4FDD, 0x505C, 0x514D, 0x5173, 0x5176, 0x518D, 0x51FA, 0x51FB, 0x5206, 0x5224, 0x5230,
	0x5269, 0x526F, 0x529B, 0x529F, 0x52A0, 0x52A8, 0x52B1, 0x5339, 0x533A, 0x5347, 0x5355, 0x5361,
	0x53D1, 0x53D6, 0x5408, 0x540E, 0x5411, 0x5417, 0x5426, 0x544A, 0x5546, 0x56DE, 0x56F0, 0x5728,
	0x578B, 0x57DF, 0x5899, 0x590D, 0x591A, 0x5931, 0x5934, 0x5956, 0x597D, 0x5982, 0x59CB, 0x5B50,
	0x5B57, 0x5B58, 0x5B88, 0x5B89, 0x5B8C, 0x5BF9, 0x5C04, 0x5C06, 0x5C31, 0x5C40, 0x5DE6, 0x5DF2,
	0x5E01, 0x5E73, 0x5E7F, 0x5E97, 0x5EA6, 0x5EFA, 0x5F00, 0x5F27, 0x5F55, 0x5F97, 0x6062, 0x60F3,
	0x610F, 0x620F, 0x6210, 0x6240, 0x624B, 0x6280, 0x62D6, 0x6307, 0x6309, 0x6392, 0x63A5, 0x641C,
	0x649E, 0x653B, 0x6559, 0x6570, 0x6574, 0x6587, 0x6599, 0x65AD, 0x65B0, 0x65B9, 0x65E0, 0x65E5,
	0x65F6, 0x662F, 0x6682, 0x6700, 0x6709, 0x672A, 0x673A, 0x6761, 0x6765, 0x67F1, 0x6807, 0x6863,
	0x699C, 0x6B22, 0x6B3E, 0x6B64, 0x6BCF, 0x6CD5, 0x6CE8, 0x6E38, 0x70B9, 0x70C1, 0x73A9, 0x73B0,
	0x7403, 0x751F, 0x754C, 0x7684, 0x76EE, 0x76F4, 0x770B, 0x77E5, 0x77ED, 0x786E, 0x79BB, 0x79EF,
	0x79FB, 0x7A0B, 0x7A0D, 0x7B49, 0x7B80, 0x7C7B, 0x7D22, 0x7EA2, 0x7EA7, 0x7EAA, 0x7EBF, 0x7EE7,
	0x7EED, 0x80A4, 0x80FD, 0x81EA, 0x8272, 0x82F1, 0x884C, 0x8863, 0x889C, 0x88C5, 0x88E4, 0x89C1,
	0x89C2, 0x8BA2, 0x8BA4, 0x8BD5, 0x8BE5, 0x8BF7, 0x8C03, 0x8D25, 0x8D2D, 0x8D39, 0x8D44, 0x8D5B,
	0x8D5E, 0x8D62, 0x8DB3, 0x8DDD, 0x8DF3, 0x8F6C, 0x8F7D, 0x8F93, 0x8FC7, 0x8FCE, 0x8FDB, 0x8FDE,
	0x9000, 0x901F, 0x9080, 0x90FD, 0x914D, 0x91CF, 0x91D1, 0x94AE, 0x9526, 0x95E8, 0x95EA, 0x95F4,
	0x9605, 0x961F, 0x9632, 0x9664, 0x968F, 0x96BE, 0x96C4, 0x9700, 0x978B, 0x9884, 0x9886, 0x989C,
	0xFF01, 0xFF0C, 0xFF1A, 0xFF1F
};

static const int kChineseTraditionalCodepoints[] = {
	0x3002, 0x300C, 0x300D, 0x4E00, 0x4E0A, 0x4E0B, 0x4E0D, 0x4E16, 0x4E2D, 0x4E3B, 0x4E86, 0x4E9B,
	0x4EBA, 0x4ECA, 0x4ED6, 0x4EE5, 0x4EFB, 0x4F4F, 0x4F55, 0x4F60, 0x4F73, 0x4F86, 0x4FDD, 0x500B,
	0x505C, 0x5074, 0x514D, 0x5165, 0x5176, 0x518D, 0x51FA, 0x5206, 0x5224, 0x5230, 0x5269, 0x526F,
	0x529B, 0x529F, 0x52D5, 0x52F5, 0x5340, 0x5347, 0x5361, 0x53D6, 0x5408, 0x5411, 0x5426, 0x544A,
	0x5546, 0x55AE, 0x55CE, 0x56DE, 0x56F0, 0x5728, 0x578B, 0x57DF, 0x591A, 0x5931, 0x597D, 0x5982,
	0x59CB, 0x5B50, 0x5B57, 0x5B58, 0x5B78, 0x5B88, 0x5B89, 0x5B8C, 0x5C04, 0x5C07, 0x5C0B, 0x5C0D,
	0x5C31, 0x5C40, 0x5DE6, 0x5DF2, 0x5E63, 0x5E73, 0x5E97, 0x5EA6, 0x5EE3, 0x5EFA, 0x5F27, 0x5F8C,
	0x5F97, 0x5FA9, 0x6062, 0x60F3, 0x610F, 0x6210, 0x6232, 0x6240, 0x624B, 0x6280, 0x62D6, 0x6307,
	0x6309, 0x6392, 0x641C, 0x649E, 0x64CA, 0x653B, 0x6557, 0x6559, 0x6574, 0x6578, 0x6587, 0x6599,
	0x65B0, 0x65B7, 0x65B9, 0x65E5, 0x662F, 0x6642, 0x66AB, 0x6700, 0x6709, 0x672A, 0x67F1, 0x689D,
	0x699C, 0x6A19, 0x6A5F, 0x6A94, 0x6B3E, 0x6B61, 0x6B64, 0x6BCF, 0x6CD5, 0x6CE8, 0x7121, 0x720D,
	0x7246, 0x734E, 0x73A9, 0x73FE, 0x7403, 0x751F, 0x754C, 0x7684, 0x76EE, 0x76F4, 0x770B, 0x77E5,
	0x77ED, 0x78BA, 0x79FB, 0x7A0D, 0x7A4D, 0x7B49, 0x7C21, 0x7D00, 0x7D05, 0x7D1A, 0x7DDA, 0x7E7C,
	0x7E8C, 0x80FD, 0x819A, 0x81EA, 0x8207, 0x8272, 0x82F1, 0x884C, 0x8863, 0x88DD, 0x8932, 0x896A,
	0x898B, 0x89C0, 0x8A02, 0x8A66, 0x8A72, 0x8A8D, 0x8ABF, 0x8ACB, 0x8B9A, 0x8CB7, 0x8CBB, 0x8CC7,
	0x8CFC, 0x8CFD, 0x8D0F, 0x8DB3, 0x8DDD, 0x8DF3, 0x8E64, 0x8F09, 0x8F38, 0x8F49, 0x8FCE, 0x8FFD,
	0x9000, 0x901F, 0x9023, 0x9032, 0x904A, 0x904E, 0x9080, 0x90FD, 0x914D, 0x91CF, 0x91D1, 0x9215,
	0x9304, 0x9326, 0x9580, 0x9583, 0x958B, 0x9593, 0x95B1, 0x95DC, 0x9632, 0x9664, 0x968A, 0x96A8,
	0x96C4, 0x96E2, 0x96E3, 0x9700, 0x978B, 0x9810, 0x9818, 0x982D, 0x984F, 0x985E, 0x9918, 0x9AD4,
	0x9AEE, 0x9EDE, 0xFF01, 0xFF0C, 0xFF1A, 0xFF1F
};

//--------------------------------------------------------------------------------------
// Every Unicode codepoint the glyph atlas needs to load, beyond the original ASCII
// 0-127 range: Latin-1 Supplement/Latin Extended-A accented letters (French, German,
// Italian, Spanish, Portuguese, Turkish), the Cyrillic alphabet (Russian), and - only
// for the two Chinese font files themselves - the CJK set above.
//--------------------------------------------------------------------------------------
static std::vector<int> getLocalizedCodepoints(const char* fontPath)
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

	std::string path(fontPath);
	if (path.find("notosanssc") != std::string::npos)
	{
		for (int cp : kChineseSimplifiedCodepoints)
			codepoints.push_back(cp);
	}
	else if (path.find("notosanstc") != std::string::npos)
	{
		for (int cp : kChineseTraditionalCodepoints)
			codepoints.push_back(cp);
	}

	return codepoints;
}
//--------------------------------------------------------------------------------------
// Decodes one UTF-8 codepoint starting at byte index i, advances i past it. Handles all
// four UTF-8 lengths - the localized string table needs 3-byte sequences for CJK
// (U+0800-U+FFFF), not just the 1/2-byte forms ASCII/Latin-1/Cyrillic fit in.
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

	if ((b0 & 0xF0) == 0xE0 && i + 2 < msg.size())
	{
		unsigned char b1 = (unsigned char)msg[i + 1];
		unsigned char b2 = (unsigned char)msg[i + 2];
		i += 3;
		return ((b0 & 0x0F) << 12) | ((b1 & 0x3F) << 6) | (b2 & 0x3F);
	}

	if ((b0 & 0xF8) == 0xF0 && i + 3 < msg.size())
	{
		unsigned char b1 = (unsigned char)msg[i + 1];
		unsigned char b2 = (unsigned char)msg[i + 2];
		unsigned char b3 = (unsigned char)msg[i + 3];
		i += 4;
		return ((b0 & 0x07) << 18) | ((b1 & 0x3F) << 12) | ((b2 & 0x3F) << 6) | (b3 & 0x3F);
	}

	// Malformed sequence - skip the lead byte rather than misreading it as a Latin-1 codepoint.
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

	std::vector<int> codepoints = getLocalizedCodepoints(path);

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


