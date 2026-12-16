#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_8635519336002336962) {
   out_8635519336002336962[0] = delta_x[0] + nom_x[0];
   out_8635519336002336962[1] = delta_x[1] + nom_x[1];
   out_8635519336002336962[2] = delta_x[2] + nom_x[2];
   out_8635519336002336962[3] = delta_x[3] + nom_x[3];
   out_8635519336002336962[4] = delta_x[4] + nom_x[4];
   out_8635519336002336962[5] = delta_x[5] + nom_x[5];
   out_8635519336002336962[6] = delta_x[6] + nom_x[6];
   out_8635519336002336962[7] = delta_x[7] + nom_x[7];
   out_8635519336002336962[8] = delta_x[8] + nom_x[8];
   out_8635519336002336962[9] = delta_x[9] + nom_x[9];
   out_8635519336002336962[10] = delta_x[10] + nom_x[10];
   out_8635519336002336962[11] = delta_x[11] + nom_x[11];
   out_8635519336002336962[12] = delta_x[12] + nom_x[12];
   out_8635519336002336962[13] = delta_x[13] + nom_x[13];
   out_8635519336002336962[14] = delta_x[14] + nom_x[14];
   out_8635519336002336962[15] = delta_x[15] + nom_x[15];
   out_8635519336002336962[16] = delta_x[16] + nom_x[16];
   out_8635519336002336962[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5352004696616792866) {
   out_5352004696616792866[0] = -nom_x[0] + true_x[0];
   out_5352004696616792866[1] = -nom_x[1] + true_x[1];
   out_5352004696616792866[2] = -nom_x[2] + true_x[2];
   out_5352004696616792866[3] = -nom_x[3] + true_x[3];
   out_5352004696616792866[4] = -nom_x[4] + true_x[4];
   out_5352004696616792866[5] = -nom_x[5] + true_x[5];
   out_5352004696616792866[6] = -nom_x[6] + true_x[6];
   out_5352004696616792866[7] = -nom_x[7] + true_x[7];
   out_5352004696616792866[8] = -nom_x[8] + true_x[8];
   out_5352004696616792866[9] = -nom_x[9] + true_x[9];
   out_5352004696616792866[10] = -nom_x[10] + true_x[10];
   out_5352004696616792866[11] = -nom_x[11] + true_x[11];
   out_5352004696616792866[12] = -nom_x[12] + true_x[12];
   out_5352004696616792866[13] = -nom_x[13] + true_x[13];
   out_5352004696616792866[14] = -nom_x[14] + true_x[14];
   out_5352004696616792866[15] = -nom_x[15] + true_x[15];
   out_5352004696616792866[16] = -nom_x[16] + true_x[16];
   out_5352004696616792866[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6086749793484546724) {
   out_6086749793484546724[0] = 1.0;
   out_6086749793484546724[1] = 0.0;
   out_6086749793484546724[2] = 0.0;
   out_6086749793484546724[3] = 0.0;
   out_6086749793484546724[4] = 0.0;
   out_6086749793484546724[5] = 0.0;
   out_6086749793484546724[6] = 0.0;
   out_6086749793484546724[7] = 0.0;
   out_6086749793484546724[8] = 0.0;
   out_6086749793484546724[9] = 0.0;
   out_6086749793484546724[10] = 0.0;
   out_6086749793484546724[11] = 0.0;
   out_6086749793484546724[12] = 0.0;
   out_6086749793484546724[13] = 0.0;
   out_6086749793484546724[14] = 0.0;
   out_6086749793484546724[15] = 0.0;
   out_6086749793484546724[16] = 0.0;
   out_6086749793484546724[17] = 0.0;
   out_6086749793484546724[18] = 0.0;
   out_6086749793484546724[19] = 1.0;
   out_6086749793484546724[20] = 0.0;
   out_6086749793484546724[21] = 0.0;
   out_6086749793484546724[22] = 0.0;
   out_6086749793484546724[23] = 0.0;
   out_6086749793484546724[24] = 0.0;
   out_6086749793484546724[25] = 0.0;
   out_6086749793484546724[26] = 0.0;
   out_6086749793484546724[27] = 0.0;
   out_6086749793484546724[28] = 0.0;
   out_6086749793484546724[29] = 0.0;
   out_6086749793484546724[30] = 0.0;
   out_6086749793484546724[31] = 0.0;
   out_6086749793484546724[32] = 0.0;
   out_6086749793484546724[33] = 0.0;
   out_6086749793484546724[34] = 0.0;
   out_6086749793484546724[35] = 0.0;
   out_6086749793484546724[36] = 0.0;
   out_6086749793484546724[37] = 0.0;
   out_6086749793484546724[38] = 1.0;
   out_6086749793484546724[39] = 0.0;
   out_6086749793484546724[40] = 0.0;
   out_6086749793484546724[41] = 0.0;
   out_6086749793484546724[42] = 0.0;
   out_6086749793484546724[43] = 0.0;
   out_6086749793484546724[44] = 0.0;
   out_6086749793484546724[45] = 0.0;
   out_6086749793484546724[46] = 0.0;
   out_6086749793484546724[47] = 0.0;
   out_6086749793484546724[48] = 0.0;
   out_6086749793484546724[49] = 0.0;
   out_6086749793484546724[50] = 0.0;
   out_6086749793484546724[51] = 0.0;
   out_6086749793484546724[52] = 0.0;
   out_6086749793484546724[53] = 0.0;
   out_6086749793484546724[54] = 0.0;
   out_6086749793484546724[55] = 0.0;
   out_6086749793484546724[56] = 0.0;
   out_6086749793484546724[57] = 1.0;
   out_6086749793484546724[58] = 0.0;
   out_6086749793484546724[59] = 0.0;
   out_6086749793484546724[60] = 0.0;
   out_6086749793484546724[61] = 0.0;
   out_6086749793484546724[62] = 0.0;
   out_6086749793484546724[63] = 0.0;
   out_6086749793484546724[64] = 0.0;
   out_6086749793484546724[65] = 0.0;
   out_6086749793484546724[66] = 0.0;
   out_6086749793484546724[67] = 0.0;
   out_6086749793484546724[68] = 0.0;
   out_6086749793484546724[69] = 0.0;
   out_6086749793484546724[70] = 0.0;
   out_6086749793484546724[71] = 0.0;
   out_6086749793484546724[72] = 0.0;
   out_6086749793484546724[73] = 0.0;
   out_6086749793484546724[74] = 0.0;
   out_6086749793484546724[75] = 0.0;
   out_6086749793484546724[76] = 1.0;
   out_6086749793484546724[77] = 0.0;
   out_6086749793484546724[78] = 0.0;
   out_6086749793484546724[79] = 0.0;
   out_6086749793484546724[80] = 0.0;
   out_6086749793484546724[81] = 0.0;
   out_6086749793484546724[82] = 0.0;
   out_6086749793484546724[83] = 0.0;
   out_6086749793484546724[84] = 0.0;
   out_6086749793484546724[85] = 0.0;
   out_6086749793484546724[86] = 0.0;
   out_6086749793484546724[87] = 0.0;
   out_6086749793484546724[88] = 0.0;
   out_6086749793484546724[89] = 0.0;
   out_6086749793484546724[90] = 0.0;
   out_6086749793484546724[91] = 0.0;
   out_6086749793484546724[92] = 0.0;
   out_6086749793484546724[93] = 0.0;
   out_6086749793484546724[94] = 0.0;
   out_6086749793484546724[95] = 1.0;
   out_6086749793484546724[96] = 0.0;
   out_6086749793484546724[97] = 0.0;
   out_6086749793484546724[98] = 0.0;
   out_6086749793484546724[99] = 0.0;
   out_6086749793484546724[100] = 0.0;
   out_6086749793484546724[101] = 0.0;
   out_6086749793484546724[102] = 0.0;
   out_6086749793484546724[103] = 0.0;
   out_6086749793484546724[104] = 0.0;
   out_6086749793484546724[105] = 0.0;
   out_6086749793484546724[106] = 0.0;
   out_6086749793484546724[107] = 0.0;
   out_6086749793484546724[108] = 0.0;
   out_6086749793484546724[109] = 0.0;
   out_6086749793484546724[110] = 0.0;
   out_6086749793484546724[111] = 0.0;
   out_6086749793484546724[112] = 0.0;
   out_6086749793484546724[113] = 0.0;
   out_6086749793484546724[114] = 1.0;
   out_6086749793484546724[115] = 0.0;
   out_6086749793484546724[116] = 0.0;
   out_6086749793484546724[117] = 0.0;
   out_6086749793484546724[118] = 0.0;
   out_6086749793484546724[119] = 0.0;
   out_6086749793484546724[120] = 0.0;
   out_6086749793484546724[121] = 0.0;
   out_6086749793484546724[122] = 0.0;
   out_6086749793484546724[123] = 0.0;
   out_6086749793484546724[124] = 0.0;
   out_6086749793484546724[125] = 0.0;
   out_6086749793484546724[126] = 0.0;
   out_6086749793484546724[127] = 0.0;
   out_6086749793484546724[128] = 0.0;
   out_6086749793484546724[129] = 0.0;
   out_6086749793484546724[130] = 0.0;
   out_6086749793484546724[131] = 0.0;
   out_6086749793484546724[132] = 0.0;
   out_6086749793484546724[133] = 1.0;
   out_6086749793484546724[134] = 0.0;
   out_6086749793484546724[135] = 0.0;
   out_6086749793484546724[136] = 0.0;
   out_6086749793484546724[137] = 0.0;
   out_6086749793484546724[138] = 0.0;
   out_6086749793484546724[139] = 0.0;
   out_6086749793484546724[140] = 0.0;
   out_6086749793484546724[141] = 0.0;
   out_6086749793484546724[142] = 0.0;
   out_6086749793484546724[143] = 0.0;
   out_6086749793484546724[144] = 0.0;
   out_6086749793484546724[145] = 0.0;
   out_6086749793484546724[146] = 0.0;
   out_6086749793484546724[147] = 0.0;
   out_6086749793484546724[148] = 0.0;
   out_6086749793484546724[149] = 0.0;
   out_6086749793484546724[150] = 0.0;
   out_6086749793484546724[151] = 0.0;
   out_6086749793484546724[152] = 1.0;
   out_6086749793484546724[153] = 0.0;
   out_6086749793484546724[154] = 0.0;
   out_6086749793484546724[155] = 0.0;
   out_6086749793484546724[156] = 0.0;
   out_6086749793484546724[157] = 0.0;
   out_6086749793484546724[158] = 0.0;
   out_6086749793484546724[159] = 0.0;
   out_6086749793484546724[160] = 0.0;
   out_6086749793484546724[161] = 0.0;
   out_6086749793484546724[162] = 0.0;
   out_6086749793484546724[163] = 0.0;
   out_6086749793484546724[164] = 0.0;
   out_6086749793484546724[165] = 0.0;
   out_6086749793484546724[166] = 0.0;
   out_6086749793484546724[167] = 0.0;
   out_6086749793484546724[168] = 0.0;
   out_6086749793484546724[169] = 0.0;
   out_6086749793484546724[170] = 0.0;
   out_6086749793484546724[171] = 1.0;
   out_6086749793484546724[172] = 0.0;
   out_6086749793484546724[173] = 0.0;
   out_6086749793484546724[174] = 0.0;
   out_6086749793484546724[175] = 0.0;
   out_6086749793484546724[176] = 0.0;
   out_6086749793484546724[177] = 0.0;
   out_6086749793484546724[178] = 0.0;
   out_6086749793484546724[179] = 0.0;
   out_6086749793484546724[180] = 0.0;
   out_6086749793484546724[181] = 0.0;
   out_6086749793484546724[182] = 0.0;
   out_6086749793484546724[183] = 0.0;
   out_6086749793484546724[184] = 0.0;
   out_6086749793484546724[185] = 0.0;
   out_6086749793484546724[186] = 0.0;
   out_6086749793484546724[187] = 0.0;
   out_6086749793484546724[188] = 0.0;
   out_6086749793484546724[189] = 0.0;
   out_6086749793484546724[190] = 1.0;
   out_6086749793484546724[191] = 0.0;
   out_6086749793484546724[192] = 0.0;
   out_6086749793484546724[193] = 0.0;
   out_6086749793484546724[194] = 0.0;
   out_6086749793484546724[195] = 0.0;
   out_6086749793484546724[196] = 0.0;
   out_6086749793484546724[197] = 0.0;
   out_6086749793484546724[198] = 0.0;
   out_6086749793484546724[199] = 0.0;
   out_6086749793484546724[200] = 0.0;
   out_6086749793484546724[201] = 0.0;
   out_6086749793484546724[202] = 0.0;
   out_6086749793484546724[203] = 0.0;
   out_6086749793484546724[204] = 0.0;
   out_6086749793484546724[205] = 0.0;
   out_6086749793484546724[206] = 0.0;
   out_6086749793484546724[207] = 0.0;
   out_6086749793484546724[208] = 0.0;
   out_6086749793484546724[209] = 1.0;
   out_6086749793484546724[210] = 0.0;
   out_6086749793484546724[211] = 0.0;
   out_6086749793484546724[212] = 0.0;
   out_6086749793484546724[213] = 0.0;
   out_6086749793484546724[214] = 0.0;
   out_6086749793484546724[215] = 0.0;
   out_6086749793484546724[216] = 0.0;
   out_6086749793484546724[217] = 0.0;
   out_6086749793484546724[218] = 0.0;
   out_6086749793484546724[219] = 0.0;
   out_6086749793484546724[220] = 0.0;
   out_6086749793484546724[221] = 0.0;
   out_6086749793484546724[222] = 0.0;
   out_6086749793484546724[223] = 0.0;
   out_6086749793484546724[224] = 0.0;
   out_6086749793484546724[225] = 0.0;
   out_6086749793484546724[226] = 0.0;
   out_6086749793484546724[227] = 0.0;
   out_6086749793484546724[228] = 1.0;
   out_6086749793484546724[229] = 0.0;
   out_6086749793484546724[230] = 0.0;
   out_6086749793484546724[231] = 0.0;
   out_6086749793484546724[232] = 0.0;
   out_6086749793484546724[233] = 0.0;
   out_6086749793484546724[234] = 0.0;
   out_6086749793484546724[235] = 0.0;
   out_6086749793484546724[236] = 0.0;
   out_6086749793484546724[237] = 0.0;
   out_6086749793484546724[238] = 0.0;
   out_6086749793484546724[239] = 0.0;
   out_6086749793484546724[240] = 0.0;
   out_6086749793484546724[241] = 0.0;
   out_6086749793484546724[242] = 0.0;
   out_6086749793484546724[243] = 0.0;
   out_6086749793484546724[244] = 0.0;
   out_6086749793484546724[245] = 0.0;
   out_6086749793484546724[246] = 0.0;
   out_6086749793484546724[247] = 1.0;
   out_6086749793484546724[248] = 0.0;
   out_6086749793484546724[249] = 0.0;
   out_6086749793484546724[250] = 0.0;
   out_6086749793484546724[251] = 0.0;
   out_6086749793484546724[252] = 0.0;
   out_6086749793484546724[253] = 0.0;
   out_6086749793484546724[254] = 0.0;
   out_6086749793484546724[255] = 0.0;
   out_6086749793484546724[256] = 0.0;
   out_6086749793484546724[257] = 0.0;
   out_6086749793484546724[258] = 0.0;
   out_6086749793484546724[259] = 0.0;
   out_6086749793484546724[260] = 0.0;
   out_6086749793484546724[261] = 0.0;
   out_6086749793484546724[262] = 0.0;
   out_6086749793484546724[263] = 0.0;
   out_6086749793484546724[264] = 0.0;
   out_6086749793484546724[265] = 0.0;
   out_6086749793484546724[266] = 1.0;
   out_6086749793484546724[267] = 0.0;
   out_6086749793484546724[268] = 0.0;
   out_6086749793484546724[269] = 0.0;
   out_6086749793484546724[270] = 0.0;
   out_6086749793484546724[271] = 0.0;
   out_6086749793484546724[272] = 0.0;
   out_6086749793484546724[273] = 0.0;
   out_6086749793484546724[274] = 0.0;
   out_6086749793484546724[275] = 0.0;
   out_6086749793484546724[276] = 0.0;
   out_6086749793484546724[277] = 0.0;
   out_6086749793484546724[278] = 0.0;
   out_6086749793484546724[279] = 0.0;
   out_6086749793484546724[280] = 0.0;
   out_6086749793484546724[281] = 0.0;
   out_6086749793484546724[282] = 0.0;
   out_6086749793484546724[283] = 0.0;
   out_6086749793484546724[284] = 0.0;
   out_6086749793484546724[285] = 1.0;
   out_6086749793484546724[286] = 0.0;
   out_6086749793484546724[287] = 0.0;
   out_6086749793484546724[288] = 0.0;
   out_6086749793484546724[289] = 0.0;
   out_6086749793484546724[290] = 0.0;
   out_6086749793484546724[291] = 0.0;
   out_6086749793484546724[292] = 0.0;
   out_6086749793484546724[293] = 0.0;
   out_6086749793484546724[294] = 0.0;
   out_6086749793484546724[295] = 0.0;
   out_6086749793484546724[296] = 0.0;
   out_6086749793484546724[297] = 0.0;
   out_6086749793484546724[298] = 0.0;
   out_6086749793484546724[299] = 0.0;
   out_6086749793484546724[300] = 0.0;
   out_6086749793484546724[301] = 0.0;
   out_6086749793484546724[302] = 0.0;
   out_6086749793484546724[303] = 0.0;
   out_6086749793484546724[304] = 1.0;
   out_6086749793484546724[305] = 0.0;
   out_6086749793484546724[306] = 0.0;
   out_6086749793484546724[307] = 0.0;
   out_6086749793484546724[308] = 0.0;
   out_6086749793484546724[309] = 0.0;
   out_6086749793484546724[310] = 0.0;
   out_6086749793484546724[311] = 0.0;
   out_6086749793484546724[312] = 0.0;
   out_6086749793484546724[313] = 0.0;
   out_6086749793484546724[314] = 0.0;
   out_6086749793484546724[315] = 0.0;
   out_6086749793484546724[316] = 0.0;
   out_6086749793484546724[317] = 0.0;
   out_6086749793484546724[318] = 0.0;
   out_6086749793484546724[319] = 0.0;
   out_6086749793484546724[320] = 0.0;
   out_6086749793484546724[321] = 0.0;
   out_6086749793484546724[322] = 0.0;
   out_6086749793484546724[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7028672168931993244) {
   out_7028672168931993244[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7028672168931993244[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7028672168931993244[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7028672168931993244[3] = dt*state[12] + state[3];
   out_7028672168931993244[4] = dt*state[13] + state[4];
   out_7028672168931993244[5] = dt*state[14] + state[5];
   out_7028672168931993244[6] = state[6];
   out_7028672168931993244[7] = state[7];
   out_7028672168931993244[8] = state[8];
   out_7028672168931993244[9] = state[9];
   out_7028672168931993244[10] = state[10];
   out_7028672168931993244[11] = state[11];
   out_7028672168931993244[12] = state[12];
   out_7028672168931993244[13] = state[13];
   out_7028672168931993244[14] = state[14];
   out_7028672168931993244[15] = state[15];
   out_7028672168931993244[16] = state[16];
   out_7028672168931993244[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5068889405257621319) {
   out_5068889405257621319[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5068889405257621319[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5068889405257621319[2] = 0;
   out_5068889405257621319[3] = 0;
   out_5068889405257621319[4] = 0;
   out_5068889405257621319[5] = 0;
   out_5068889405257621319[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5068889405257621319[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5068889405257621319[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5068889405257621319[9] = 0;
   out_5068889405257621319[10] = 0;
   out_5068889405257621319[11] = 0;
   out_5068889405257621319[12] = 0;
   out_5068889405257621319[13] = 0;
   out_5068889405257621319[14] = 0;
   out_5068889405257621319[15] = 0;
   out_5068889405257621319[16] = 0;
   out_5068889405257621319[17] = 0;
   out_5068889405257621319[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5068889405257621319[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5068889405257621319[20] = 0;
   out_5068889405257621319[21] = 0;
   out_5068889405257621319[22] = 0;
   out_5068889405257621319[23] = 0;
   out_5068889405257621319[24] = 0;
   out_5068889405257621319[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5068889405257621319[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5068889405257621319[27] = 0;
   out_5068889405257621319[28] = 0;
   out_5068889405257621319[29] = 0;
   out_5068889405257621319[30] = 0;
   out_5068889405257621319[31] = 0;
   out_5068889405257621319[32] = 0;
   out_5068889405257621319[33] = 0;
   out_5068889405257621319[34] = 0;
   out_5068889405257621319[35] = 0;
   out_5068889405257621319[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5068889405257621319[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5068889405257621319[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5068889405257621319[39] = 0;
   out_5068889405257621319[40] = 0;
   out_5068889405257621319[41] = 0;
   out_5068889405257621319[42] = 0;
   out_5068889405257621319[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5068889405257621319[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5068889405257621319[45] = 0;
   out_5068889405257621319[46] = 0;
   out_5068889405257621319[47] = 0;
   out_5068889405257621319[48] = 0;
   out_5068889405257621319[49] = 0;
   out_5068889405257621319[50] = 0;
   out_5068889405257621319[51] = 0;
   out_5068889405257621319[52] = 0;
   out_5068889405257621319[53] = 0;
   out_5068889405257621319[54] = 0;
   out_5068889405257621319[55] = 0;
   out_5068889405257621319[56] = 0;
   out_5068889405257621319[57] = 1;
   out_5068889405257621319[58] = 0;
   out_5068889405257621319[59] = 0;
   out_5068889405257621319[60] = 0;
   out_5068889405257621319[61] = 0;
   out_5068889405257621319[62] = 0;
   out_5068889405257621319[63] = 0;
   out_5068889405257621319[64] = 0;
   out_5068889405257621319[65] = 0;
   out_5068889405257621319[66] = dt;
   out_5068889405257621319[67] = 0;
   out_5068889405257621319[68] = 0;
   out_5068889405257621319[69] = 0;
   out_5068889405257621319[70] = 0;
   out_5068889405257621319[71] = 0;
   out_5068889405257621319[72] = 0;
   out_5068889405257621319[73] = 0;
   out_5068889405257621319[74] = 0;
   out_5068889405257621319[75] = 0;
   out_5068889405257621319[76] = 1;
   out_5068889405257621319[77] = 0;
   out_5068889405257621319[78] = 0;
   out_5068889405257621319[79] = 0;
   out_5068889405257621319[80] = 0;
   out_5068889405257621319[81] = 0;
   out_5068889405257621319[82] = 0;
   out_5068889405257621319[83] = 0;
   out_5068889405257621319[84] = 0;
   out_5068889405257621319[85] = dt;
   out_5068889405257621319[86] = 0;
   out_5068889405257621319[87] = 0;
   out_5068889405257621319[88] = 0;
   out_5068889405257621319[89] = 0;
   out_5068889405257621319[90] = 0;
   out_5068889405257621319[91] = 0;
   out_5068889405257621319[92] = 0;
   out_5068889405257621319[93] = 0;
   out_5068889405257621319[94] = 0;
   out_5068889405257621319[95] = 1;
   out_5068889405257621319[96] = 0;
   out_5068889405257621319[97] = 0;
   out_5068889405257621319[98] = 0;
   out_5068889405257621319[99] = 0;
   out_5068889405257621319[100] = 0;
   out_5068889405257621319[101] = 0;
   out_5068889405257621319[102] = 0;
   out_5068889405257621319[103] = 0;
   out_5068889405257621319[104] = dt;
   out_5068889405257621319[105] = 0;
   out_5068889405257621319[106] = 0;
   out_5068889405257621319[107] = 0;
   out_5068889405257621319[108] = 0;
   out_5068889405257621319[109] = 0;
   out_5068889405257621319[110] = 0;
   out_5068889405257621319[111] = 0;
   out_5068889405257621319[112] = 0;
   out_5068889405257621319[113] = 0;
   out_5068889405257621319[114] = 1;
   out_5068889405257621319[115] = 0;
   out_5068889405257621319[116] = 0;
   out_5068889405257621319[117] = 0;
   out_5068889405257621319[118] = 0;
   out_5068889405257621319[119] = 0;
   out_5068889405257621319[120] = 0;
   out_5068889405257621319[121] = 0;
   out_5068889405257621319[122] = 0;
   out_5068889405257621319[123] = 0;
   out_5068889405257621319[124] = 0;
   out_5068889405257621319[125] = 0;
   out_5068889405257621319[126] = 0;
   out_5068889405257621319[127] = 0;
   out_5068889405257621319[128] = 0;
   out_5068889405257621319[129] = 0;
   out_5068889405257621319[130] = 0;
   out_5068889405257621319[131] = 0;
   out_5068889405257621319[132] = 0;
   out_5068889405257621319[133] = 1;
   out_5068889405257621319[134] = 0;
   out_5068889405257621319[135] = 0;
   out_5068889405257621319[136] = 0;
   out_5068889405257621319[137] = 0;
   out_5068889405257621319[138] = 0;
   out_5068889405257621319[139] = 0;
   out_5068889405257621319[140] = 0;
   out_5068889405257621319[141] = 0;
   out_5068889405257621319[142] = 0;
   out_5068889405257621319[143] = 0;
   out_5068889405257621319[144] = 0;
   out_5068889405257621319[145] = 0;
   out_5068889405257621319[146] = 0;
   out_5068889405257621319[147] = 0;
   out_5068889405257621319[148] = 0;
   out_5068889405257621319[149] = 0;
   out_5068889405257621319[150] = 0;
   out_5068889405257621319[151] = 0;
   out_5068889405257621319[152] = 1;
   out_5068889405257621319[153] = 0;
   out_5068889405257621319[154] = 0;
   out_5068889405257621319[155] = 0;
   out_5068889405257621319[156] = 0;
   out_5068889405257621319[157] = 0;
   out_5068889405257621319[158] = 0;
   out_5068889405257621319[159] = 0;
   out_5068889405257621319[160] = 0;
   out_5068889405257621319[161] = 0;
   out_5068889405257621319[162] = 0;
   out_5068889405257621319[163] = 0;
   out_5068889405257621319[164] = 0;
   out_5068889405257621319[165] = 0;
   out_5068889405257621319[166] = 0;
   out_5068889405257621319[167] = 0;
   out_5068889405257621319[168] = 0;
   out_5068889405257621319[169] = 0;
   out_5068889405257621319[170] = 0;
   out_5068889405257621319[171] = 1;
   out_5068889405257621319[172] = 0;
   out_5068889405257621319[173] = 0;
   out_5068889405257621319[174] = 0;
   out_5068889405257621319[175] = 0;
   out_5068889405257621319[176] = 0;
   out_5068889405257621319[177] = 0;
   out_5068889405257621319[178] = 0;
   out_5068889405257621319[179] = 0;
   out_5068889405257621319[180] = 0;
   out_5068889405257621319[181] = 0;
   out_5068889405257621319[182] = 0;
   out_5068889405257621319[183] = 0;
   out_5068889405257621319[184] = 0;
   out_5068889405257621319[185] = 0;
   out_5068889405257621319[186] = 0;
   out_5068889405257621319[187] = 0;
   out_5068889405257621319[188] = 0;
   out_5068889405257621319[189] = 0;
   out_5068889405257621319[190] = 1;
   out_5068889405257621319[191] = 0;
   out_5068889405257621319[192] = 0;
   out_5068889405257621319[193] = 0;
   out_5068889405257621319[194] = 0;
   out_5068889405257621319[195] = 0;
   out_5068889405257621319[196] = 0;
   out_5068889405257621319[197] = 0;
   out_5068889405257621319[198] = 0;
   out_5068889405257621319[199] = 0;
   out_5068889405257621319[200] = 0;
   out_5068889405257621319[201] = 0;
   out_5068889405257621319[202] = 0;
   out_5068889405257621319[203] = 0;
   out_5068889405257621319[204] = 0;
   out_5068889405257621319[205] = 0;
   out_5068889405257621319[206] = 0;
   out_5068889405257621319[207] = 0;
   out_5068889405257621319[208] = 0;
   out_5068889405257621319[209] = 1;
   out_5068889405257621319[210] = 0;
   out_5068889405257621319[211] = 0;
   out_5068889405257621319[212] = 0;
   out_5068889405257621319[213] = 0;
   out_5068889405257621319[214] = 0;
   out_5068889405257621319[215] = 0;
   out_5068889405257621319[216] = 0;
   out_5068889405257621319[217] = 0;
   out_5068889405257621319[218] = 0;
   out_5068889405257621319[219] = 0;
   out_5068889405257621319[220] = 0;
   out_5068889405257621319[221] = 0;
   out_5068889405257621319[222] = 0;
   out_5068889405257621319[223] = 0;
   out_5068889405257621319[224] = 0;
   out_5068889405257621319[225] = 0;
   out_5068889405257621319[226] = 0;
   out_5068889405257621319[227] = 0;
   out_5068889405257621319[228] = 1;
   out_5068889405257621319[229] = 0;
   out_5068889405257621319[230] = 0;
   out_5068889405257621319[231] = 0;
   out_5068889405257621319[232] = 0;
   out_5068889405257621319[233] = 0;
   out_5068889405257621319[234] = 0;
   out_5068889405257621319[235] = 0;
   out_5068889405257621319[236] = 0;
   out_5068889405257621319[237] = 0;
   out_5068889405257621319[238] = 0;
   out_5068889405257621319[239] = 0;
   out_5068889405257621319[240] = 0;
   out_5068889405257621319[241] = 0;
   out_5068889405257621319[242] = 0;
   out_5068889405257621319[243] = 0;
   out_5068889405257621319[244] = 0;
   out_5068889405257621319[245] = 0;
   out_5068889405257621319[246] = 0;
   out_5068889405257621319[247] = 1;
   out_5068889405257621319[248] = 0;
   out_5068889405257621319[249] = 0;
   out_5068889405257621319[250] = 0;
   out_5068889405257621319[251] = 0;
   out_5068889405257621319[252] = 0;
   out_5068889405257621319[253] = 0;
   out_5068889405257621319[254] = 0;
   out_5068889405257621319[255] = 0;
   out_5068889405257621319[256] = 0;
   out_5068889405257621319[257] = 0;
   out_5068889405257621319[258] = 0;
   out_5068889405257621319[259] = 0;
   out_5068889405257621319[260] = 0;
   out_5068889405257621319[261] = 0;
   out_5068889405257621319[262] = 0;
   out_5068889405257621319[263] = 0;
   out_5068889405257621319[264] = 0;
   out_5068889405257621319[265] = 0;
   out_5068889405257621319[266] = 1;
   out_5068889405257621319[267] = 0;
   out_5068889405257621319[268] = 0;
   out_5068889405257621319[269] = 0;
   out_5068889405257621319[270] = 0;
   out_5068889405257621319[271] = 0;
   out_5068889405257621319[272] = 0;
   out_5068889405257621319[273] = 0;
   out_5068889405257621319[274] = 0;
   out_5068889405257621319[275] = 0;
   out_5068889405257621319[276] = 0;
   out_5068889405257621319[277] = 0;
   out_5068889405257621319[278] = 0;
   out_5068889405257621319[279] = 0;
   out_5068889405257621319[280] = 0;
   out_5068889405257621319[281] = 0;
   out_5068889405257621319[282] = 0;
   out_5068889405257621319[283] = 0;
   out_5068889405257621319[284] = 0;
   out_5068889405257621319[285] = 1;
   out_5068889405257621319[286] = 0;
   out_5068889405257621319[287] = 0;
   out_5068889405257621319[288] = 0;
   out_5068889405257621319[289] = 0;
   out_5068889405257621319[290] = 0;
   out_5068889405257621319[291] = 0;
   out_5068889405257621319[292] = 0;
   out_5068889405257621319[293] = 0;
   out_5068889405257621319[294] = 0;
   out_5068889405257621319[295] = 0;
   out_5068889405257621319[296] = 0;
   out_5068889405257621319[297] = 0;
   out_5068889405257621319[298] = 0;
   out_5068889405257621319[299] = 0;
   out_5068889405257621319[300] = 0;
   out_5068889405257621319[301] = 0;
   out_5068889405257621319[302] = 0;
   out_5068889405257621319[303] = 0;
   out_5068889405257621319[304] = 1;
   out_5068889405257621319[305] = 0;
   out_5068889405257621319[306] = 0;
   out_5068889405257621319[307] = 0;
   out_5068889405257621319[308] = 0;
   out_5068889405257621319[309] = 0;
   out_5068889405257621319[310] = 0;
   out_5068889405257621319[311] = 0;
   out_5068889405257621319[312] = 0;
   out_5068889405257621319[313] = 0;
   out_5068889405257621319[314] = 0;
   out_5068889405257621319[315] = 0;
   out_5068889405257621319[316] = 0;
   out_5068889405257621319[317] = 0;
   out_5068889405257621319[318] = 0;
   out_5068889405257621319[319] = 0;
   out_5068889405257621319[320] = 0;
   out_5068889405257621319[321] = 0;
   out_5068889405257621319[322] = 0;
   out_5068889405257621319[323] = 1;
}
void h_4(double *state, double *unused, double *out_4565656887326881784) {
   out_4565656887326881784[0] = state[6] + state[9];
   out_4565656887326881784[1] = state[7] + state[10];
   out_4565656887326881784[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_205118493095597494) {
   out_205118493095597494[0] = 0;
   out_205118493095597494[1] = 0;
   out_205118493095597494[2] = 0;
   out_205118493095597494[3] = 0;
   out_205118493095597494[4] = 0;
   out_205118493095597494[5] = 0;
   out_205118493095597494[6] = 1;
   out_205118493095597494[7] = 0;
   out_205118493095597494[8] = 0;
   out_205118493095597494[9] = 1;
   out_205118493095597494[10] = 0;
   out_205118493095597494[11] = 0;
   out_205118493095597494[12] = 0;
   out_205118493095597494[13] = 0;
   out_205118493095597494[14] = 0;
   out_205118493095597494[15] = 0;
   out_205118493095597494[16] = 0;
   out_205118493095597494[17] = 0;
   out_205118493095597494[18] = 0;
   out_205118493095597494[19] = 0;
   out_205118493095597494[20] = 0;
   out_205118493095597494[21] = 0;
   out_205118493095597494[22] = 0;
   out_205118493095597494[23] = 0;
   out_205118493095597494[24] = 0;
   out_205118493095597494[25] = 1;
   out_205118493095597494[26] = 0;
   out_205118493095597494[27] = 0;
   out_205118493095597494[28] = 1;
   out_205118493095597494[29] = 0;
   out_205118493095597494[30] = 0;
   out_205118493095597494[31] = 0;
   out_205118493095597494[32] = 0;
   out_205118493095597494[33] = 0;
   out_205118493095597494[34] = 0;
   out_205118493095597494[35] = 0;
   out_205118493095597494[36] = 0;
   out_205118493095597494[37] = 0;
   out_205118493095597494[38] = 0;
   out_205118493095597494[39] = 0;
   out_205118493095597494[40] = 0;
   out_205118493095597494[41] = 0;
   out_205118493095597494[42] = 0;
   out_205118493095597494[43] = 0;
   out_205118493095597494[44] = 1;
   out_205118493095597494[45] = 0;
   out_205118493095597494[46] = 0;
   out_205118493095597494[47] = 1;
   out_205118493095597494[48] = 0;
   out_205118493095597494[49] = 0;
   out_205118493095597494[50] = 0;
   out_205118493095597494[51] = 0;
   out_205118493095597494[52] = 0;
   out_205118493095597494[53] = 0;
}
void h_10(double *state, double *unused, double *out_4584103962542585077) {
   out_4584103962542585077[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4584103962542585077[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4584103962542585077[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6715797181738789362) {
   out_6715797181738789362[0] = 0;
   out_6715797181738789362[1] = 9.8100000000000005*cos(state[1]);
   out_6715797181738789362[2] = 0;
   out_6715797181738789362[3] = 0;
   out_6715797181738789362[4] = -state[8];
   out_6715797181738789362[5] = state[7];
   out_6715797181738789362[6] = 0;
   out_6715797181738789362[7] = state[5];
   out_6715797181738789362[8] = -state[4];
   out_6715797181738789362[9] = 0;
   out_6715797181738789362[10] = 0;
   out_6715797181738789362[11] = 0;
   out_6715797181738789362[12] = 1;
   out_6715797181738789362[13] = 0;
   out_6715797181738789362[14] = 0;
   out_6715797181738789362[15] = 1;
   out_6715797181738789362[16] = 0;
   out_6715797181738789362[17] = 0;
   out_6715797181738789362[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6715797181738789362[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6715797181738789362[20] = 0;
   out_6715797181738789362[21] = state[8];
   out_6715797181738789362[22] = 0;
   out_6715797181738789362[23] = -state[6];
   out_6715797181738789362[24] = -state[5];
   out_6715797181738789362[25] = 0;
   out_6715797181738789362[26] = state[3];
   out_6715797181738789362[27] = 0;
   out_6715797181738789362[28] = 0;
   out_6715797181738789362[29] = 0;
   out_6715797181738789362[30] = 0;
   out_6715797181738789362[31] = 1;
   out_6715797181738789362[32] = 0;
   out_6715797181738789362[33] = 0;
   out_6715797181738789362[34] = 1;
   out_6715797181738789362[35] = 0;
   out_6715797181738789362[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6715797181738789362[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6715797181738789362[38] = 0;
   out_6715797181738789362[39] = -state[7];
   out_6715797181738789362[40] = state[6];
   out_6715797181738789362[41] = 0;
   out_6715797181738789362[42] = state[4];
   out_6715797181738789362[43] = -state[3];
   out_6715797181738789362[44] = 0;
   out_6715797181738789362[45] = 0;
   out_6715797181738789362[46] = 0;
   out_6715797181738789362[47] = 0;
   out_6715797181738789362[48] = 0;
   out_6715797181738789362[49] = 0;
   out_6715797181738789362[50] = 1;
   out_6715797181738789362[51] = 0;
   out_6715797181738789362[52] = 0;
   out_6715797181738789362[53] = 1;
}
void h_13(double *state, double *unused, double *out_5957847570730799675) {
   out_5957847570730799675[0] = state[3];
   out_5957847570730799675[1] = state[4];
   out_5957847570730799675[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3007155332236735307) {
   out_3007155332236735307[0] = 0;
   out_3007155332236735307[1] = 0;
   out_3007155332236735307[2] = 0;
   out_3007155332236735307[3] = 1;
   out_3007155332236735307[4] = 0;
   out_3007155332236735307[5] = 0;
   out_3007155332236735307[6] = 0;
   out_3007155332236735307[7] = 0;
   out_3007155332236735307[8] = 0;
   out_3007155332236735307[9] = 0;
   out_3007155332236735307[10] = 0;
   out_3007155332236735307[11] = 0;
   out_3007155332236735307[12] = 0;
   out_3007155332236735307[13] = 0;
   out_3007155332236735307[14] = 0;
   out_3007155332236735307[15] = 0;
   out_3007155332236735307[16] = 0;
   out_3007155332236735307[17] = 0;
   out_3007155332236735307[18] = 0;
   out_3007155332236735307[19] = 0;
   out_3007155332236735307[20] = 0;
   out_3007155332236735307[21] = 0;
   out_3007155332236735307[22] = 1;
   out_3007155332236735307[23] = 0;
   out_3007155332236735307[24] = 0;
   out_3007155332236735307[25] = 0;
   out_3007155332236735307[26] = 0;
   out_3007155332236735307[27] = 0;
   out_3007155332236735307[28] = 0;
   out_3007155332236735307[29] = 0;
   out_3007155332236735307[30] = 0;
   out_3007155332236735307[31] = 0;
   out_3007155332236735307[32] = 0;
   out_3007155332236735307[33] = 0;
   out_3007155332236735307[34] = 0;
   out_3007155332236735307[35] = 0;
   out_3007155332236735307[36] = 0;
   out_3007155332236735307[37] = 0;
   out_3007155332236735307[38] = 0;
   out_3007155332236735307[39] = 0;
   out_3007155332236735307[40] = 0;
   out_3007155332236735307[41] = 1;
   out_3007155332236735307[42] = 0;
   out_3007155332236735307[43] = 0;
   out_3007155332236735307[44] = 0;
   out_3007155332236735307[45] = 0;
   out_3007155332236735307[46] = 0;
   out_3007155332236735307[47] = 0;
   out_3007155332236735307[48] = 0;
   out_3007155332236735307[49] = 0;
   out_3007155332236735307[50] = 0;
   out_3007155332236735307[51] = 0;
   out_3007155332236735307[52] = 0;
   out_3007155332236735307[53] = 0;
}
void h_14(double *state, double *unused, double *out_6393540017913556500) {
   out_6393540017913556500[0] = state[6];
   out_6393540017913556500[1] = state[7];
   out_6393540017913556500[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3758122363243887035) {
   out_3758122363243887035[0] = 0;
   out_3758122363243887035[1] = 0;
   out_3758122363243887035[2] = 0;
   out_3758122363243887035[3] = 0;
   out_3758122363243887035[4] = 0;
   out_3758122363243887035[5] = 0;
   out_3758122363243887035[6] = 1;
   out_3758122363243887035[7] = 0;
   out_3758122363243887035[8] = 0;
   out_3758122363243887035[9] = 0;
   out_3758122363243887035[10] = 0;
   out_3758122363243887035[11] = 0;
   out_3758122363243887035[12] = 0;
   out_3758122363243887035[13] = 0;
   out_3758122363243887035[14] = 0;
   out_3758122363243887035[15] = 0;
   out_3758122363243887035[16] = 0;
   out_3758122363243887035[17] = 0;
   out_3758122363243887035[18] = 0;
   out_3758122363243887035[19] = 0;
   out_3758122363243887035[20] = 0;
   out_3758122363243887035[21] = 0;
   out_3758122363243887035[22] = 0;
   out_3758122363243887035[23] = 0;
   out_3758122363243887035[24] = 0;
   out_3758122363243887035[25] = 1;
   out_3758122363243887035[26] = 0;
   out_3758122363243887035[27] = 0;
   out_3758122363243887035[28] = 0;
   out_3758122363243887035[29] = 0;
   out_3758122363243887035[30] = 0;
   out_3758122363243887035[31] = 0;
   out_3758122363243887035[32] = 0;
   out_3758122363243887035[33] = 0;
   out_3758122363243887035[34] = 0;
   out_3758122363243887035[35] = 0;
   out_3758122363243887035[36] = 0;
   out_3758122363243887035[37] = 0;
   out_3758122363243887035[38] = 0;
   out_3758122363243887035[39] = 0;
   out_3758122363243887035[40] = 0;
   out_3758122363243887035[41] = 0;
   out_3758122363243887035[42] = 0;
   out_3758122363243887035[43] = 0;
   out_3758122363243887035[44] = 1;
   out_3758122363243887035[45] = 0;
   out_3758122363243887035[46] = 0;
   out_3758122363243887035[47] = 0;
   out_3758122363243887035[48] = 0;
   out_3758122363243887035[49] = 0;
   out_3758122363243887035[50] = 0;
   out_3758122363243887035[51] = 0;
   out_3758122363243887035[52] = 0;
   out_3758122363243887035[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_8635519336002336962) {
  err_fun(nom_x, delta_x, out_8635519336002336962);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5352004696616792866) {
  inv_err_fun(nom_x, true_x, out_5352004696616792866);
}
void pose_H_mod_fun(double *state, double *out_6086749793484546724) {
  H_mod_fun(state, out_6086749793484546724);
}
void pose_f_fun(double *state, double dt, double *out_7028672168931993244) {
  f_fun(state,  dt, out_7028672168931993244);
}
void pose_F_fun(double *state, double dt, double *out_5068889405257621319) {
  F_fun(state,  dt, out_5068889405257621319);
}
void pose_h_4(double *state, double *unused, double *out_4565656887326881784) {
  h_4(state, unused, out_4565656887326881784);
}
void pose_H_4(double *state, double *unused, double *out_205118493095597494) {
  H_4(state, unused, out_205118493095597494);
}
void pose_h_10(double *state, double *unused, double *out_4584103962542585077) {
  h_10(state, unused, out_4584103962542585077);
}
void pose_H_10(double *state, double *unused, double *out_6715797181738789362) {
  H_10(state, unused, out_6715797181738789362);
}
void pose_h_13(double *state, double *unused, double *out_5957847570730799675) {
  h_13(state, unused, out_5957847570730799675);
}
void pose_H_13(double *state, double *unused, double *out_3007155332236735307) {
  H_13(state, unused, out_3007155332236735307);
}
void pose_h_14(double *state, double *unused, double *out_6393540017913556500) {
  h_14(state, unused, out_6393540017913556500);
}
void pose_H_14(double *state, double *unused, double *out_3758122363243887035) {
  H_14(state, unused, out_3758122363243887035);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
