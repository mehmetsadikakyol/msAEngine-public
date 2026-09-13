#include "flags.h"

std::string mFlagNames[MAX_FLAGS];


void flags::init()
{

    mFlagNames[0] = "AD";
	mFlagNames[1] = "AE";
	mFlagNames[2] = "AF";
	mFlagNames[3] = "AG";
	mFlagNames[4] = "AI";
	mFlagNames[5] = "AL";
	mFlagNames[6] = "AM";
	mFlagNames[7] = "AN";
	mFlagNames[8] = "AO";
	mFlagNames[9] = "AR";

	mFlagNames[10] = "AT";
	mFlagNames[11] = "AU";
	mFlagNames[12] = "AW";
	mFlagNames[13] = "AZ";
	mFlagNames[14] = "BA";
	mFlagNames[15] = "BB";
	mFlagNames[16] = "BD";
	mFlagNames[17] = "BE";
	mFlagNames[18] = "BF";
	mFlagNames[19] = "BG";

	mFlagNames[20] = "BH";
	mFlagNames[21] = "BI";
	mFlagNames[22] = "BJ";
	mFlagNames[23] = "BM";
	mFlagNames[24] = "BN";
	mFlagNames[25] = "BO";
	mFlagNames[26] = "BR";
	mFlagNames[27] = "BS";
	mFlagNames[28] = "BT";
	mFlagNames[29] = "BW";

	mFlagNames[30] = "BY";
	mFlagNames[31] = "BZ";
	mFlagNames[32] = "CA";
	mFlagNames[33] = "CC";
	mFlagNames[34] = "CD";
	mFlagNames[35] = "CF";
	mFlagNames[36] = "CG";
	mFlagNames[37] = "CH";
	mFlagNames[38] = "CI";
	mFlagNames[39] = "CK";

	mFlagNames[40] = "CL";
	mFlagNames[41] = "CM";
	mFlagNames[42] = "CN";
	mFlagNames[43] = "CO";
	mFlagNames[44] = "CR";
	mFlagNames[45] = "CU";
	mFlagNames[46] = "CV";
	mFlagNames[47] = "CX";
	mFlagNames[48] = "CZ";
	mFlagNames[49] = "DE";

	mFlagNames[50] = "DJ";
	mFlagNames[51] = "DK";
	mFlagNames[52] = "DM";
	mFlagNames[53] = "DO";
	mFlagNames[54] = "DZ";
	mFlagNames[55] = "EC";
	mFlagNames[56] = "EE";
	mFlagNames[57] = "EG";
	mFlagNames[58] = "EH";
	mFlagNames[59] = "ER";

	mFlagNames[60] = "ES";
	mFlagNames[61] = "ET";
	mFlagNames[62] = "FI";
	mFlagNames[63] = "FJ";
	mFlagNames[64] = "FK";
	mFlagNames[65] = "FM";
	mFlagNames[66] = "FO";
	mFlagNames[67] = "FR";
	mFlagNames[68] = "GA";
	mFlagNames[69] = "GB";

	mFlagNames[70] = "GD";
	mFlagNames[71] = "GE";
	mFlagNames[72] = "GF";
	mFlagNames[73] = "GH";
	mFlagNames[74] = "GI";
	mFlagNames[75] = "GL";
	mFlagNames[76] = "GM";
	mFlagNames[77] = "GN";
	mFlagNames[78] = "GP";
	mFlagNames[79] = "GQ";

	mFlagNames[80] = "GR";
	mFlagNames[81] = "GT";
	mFlagNames[82] = "GW";
	mFlagNames[83] = "GY";
	mFlagNames[84] = "HK";
	mFlagNames[85] = "HN";
	mFlagNames[86] = "HR";
	mFlagNames[87] = "HT";
	mFlagNames[88] = "HU";
	mFlagNames[89] = "ID";

	mFlagNames[90] = "IE";
	mFlagNames[91] = "IL";
	mFlagNames[92] = "IN";
	mFlagNames[93] = "IQ";
	mFlagNames[94] = "IR";
	mFlagNames[95] = "IS";
	mFlagNames[96] = "IT";
	mFlagNames[97] = "JM";
	mFlagNames[98] = "JO";
	mFlagNames[99] = "JP";


	mFlagNames[100] = "KE";
	mFlagNames[101] = "KG";
	mFlagNames[102] = "KH";
	mFlagNames[103] = "KI";
	mFlagNames[104] = "KM";
	mFlagNames[105] = "KN";
	mFlagNames[106] = "KP";
	mFlagNames[107] = "KR";
	mFlagNames[108] = "KW";
	mFlagNames[109] = "KY";

	mFlagNames[110] = "KZ";
	mFlagNames[111] = "LA";
	mFlagNames[112] = "LB";
	mFlagNames[113] = "LC";
	mFlagNames[114] = "LK";
	mFlagNames[115] = "LR";
	mFlagNames[116] = "LS";
	mFlagNames[117] = "LT";
	mFlagNames[118] = "LU";
	mFlagNames[119] = "LV";

	mFlagNames[120] = "LY";
	mFlagNames[121] = "MA";
	mFlagNames[122] = "MD";
	mFlagNames[123] = "MG";
	mFlagNames[124] = "MH";
	mFlagNames[125] = "MK";
	mFlagNames[126] = "ML";
	mFlagNames[127] = "MM";
	mFlagNames[128] = "MN";
	mFlagNames[129] = "MO";

	mFlagNames[130] = "MP";
	mFlagNames[131] = "MQ";
	mFlagNames[132] = "MR";
	mFlagNames[133] = "MS";
	mFlagNames[134] = "MT";
	mFlagNames[135] = "MU";
	mFlagNames[136] = "MV";
	mFlagNames[137] = "MW";
	mFlagNames[138] = "MX";
	mFlagNames[139] = "MY";

	mFlagNames[140] = "MZ";
	mFlagNames[141] = "NA";
	mFlagNames[142] = "NC";
	mFlagNames[143] = "NE";
	mFlagNames[144] = "NF";
	mFlagNames[145] = "NG";
	mFlagNames[146] = "NI";
	mFlagNames[147] = "NL";
	mFlagNames[148] = "NO";
	mFlagNames[149] = "NP";

	mFlagNames[150] = "NR";
	mFlagNames[151] = "NU";
	mFlagNames[152] = "NZ";
	mFlagNames[153] = "OM";
	mFlagNames[154] = "PA";
	mFlagNames[155] = "PE";
	mFlagNames[156] = "PF";
	mFlagNames[157] = "PG";
	mFlagNames[158] = "PH";
	mFlagNames[159] = "PK";

	mFlagNames[160] = "PL";
	mFlagNames[161] = "PM";
	mFlagNames[162] = "PN";
	mFlagNames[163] = "PR";
	mFlagNames[164] = "PS";
	mFlagNames[165] = "PT";
	mFlagNames[166] = "PW";
	mFlagNames[167] = "PY";
	mFlagNames[168] = "QA";
	mFlagNames[169] = "RE";

	mFlagNames[170] = "RO";
	mFlagNames[171] = "RU";
	mFlagNames[172] = "RW";
	mFlagNames[173] = "SA";
	mFlagNames[174] = "SB";
	mFlagNames[175] = "SC";
	mFlagNames[176] = "SD";
	mFlagNames[177] = "SE";
	mFlagNames[178] = "SG";
	mFlagNames[179] = "SH";

	mFlagNames[180] = "SI";
	mFlagNames[181] = "SK";
	mFlagNames[182] = "SL";
	mFlagNames[183] = "SM";
	mFlagNames[184] = "SN";
	mFlagNames[185] = "SO";
	mFlagNames[186] = "SR";
	mFlagNames[187] = "ST";
	mFlagNames[188] = "SV";
	mFlagNames[189] = "SY";

	mFlagNames[190] = "SZ";
	mFlagNames[191] = "TC";
	mFlagNames[192] = "TD";
	mFlagNames[193] = "TG";
	mFlagNames[194] = "TH";
	mFlagNames[195] = "TJ";
	mFlagNames[196] = "TK";
	mFlagNames[197] = "TM";
	mFlagNames[198] = "TN";
	mFlagNames[199] = "TO";

	mFlagNames[200] = "TP";
	mFlagNames[201] = "TR";
	mFlagNames[202] = "TT";
	mFlagNames[203] = "TV";
	mFlagNames[204] = "TW";
	mFlagNames[205] = "TZ";
	mFlagNames[206] = "UA";
	mFlagNames[207] = "UG";
	mFlagNames[208] = "UK";
	mFlagNames[209] = "US";

	mFlagNames[210] = "UY";
	mFlagNames[211] = "UZ";
	mFlagNames[212] = "VC";
	mFlagNames[213] = "VE";
	mFlagNames[214] = "VG";
	mFlagNames[215] = "VN";
	mFlagNames[216] = "VU";
	mFlagNames[217] = "WF";
	mFlagNames[218] = "WS";
	mFlagNames[219] = "YE";

	mFlagNames[220] = "YU";
	mFlagNames[221] = "ZA";
	mFlagNames[222] = "ZM";
	mFlagNames[223] = "ZR";
	mFlagNames[224] = "ZW";
	mFlagNames[225] = "WA";
	mFlagNames[226] = "CT";
}

int flags::getCountryIndex(std::string countryCode)
{

    for (int i = 0; i < MAX_FLAGS; i++)
    {
        if(mFlagNames[i].compare(countryCode) == 0)
        {
            return i;
        }
    }
    return 209;

}

std::string flags::getCountry(int index)
{
	return mFlagNames[index];
}
