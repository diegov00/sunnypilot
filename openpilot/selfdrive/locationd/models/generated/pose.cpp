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
void err_fun(double *nom_x, double *delta_x, double *out_3449996468590894027) {
   out_3449996468590894027[0] = delta_x[0] + nom_x[0];
   out_3449996468590894027[1] = delta_x[1] + nom_x[1];
   out_3449996468590894027[2] = delta_x[2] + nom_x[2];
   out_3449996468590894027[3] = delta_x[3] + nom_x[3];
   out_3449996468590894027[4] = delta_x[4] + nom_x[4];
   out_3449996468590894027[5] = delta_x[5] + nom_x[5];
   out_3449996468590894027[6] = delta_x[6] + nom_x[6];
   out_3449996468590894027[7] = delta_x[7] + nom_x[7];
   out_3449996468590894027[8] = delta_x[8] + nom_x[8];
   out_3449996468590894027[9] = delta_x[9] + nom_x[9];
   out_3449996468590894027[10] = delta_x[10] + nom_x[10];
   out_3449996468590894027[11] = delta_x[11] + nom_x[11];
   out_3449996468590894027[12] = delta_x[12] + nom_x[12];
   out_3449996468590894027[13] = delta_x[13] + nom_x[13];
   out_3449996468590894027[14] = delta_x[14] + nom_x[14];
   out_3449996468590894027[15] = delta_x[15] + nom_x[15];
   out_3449996468590894027[16] = delta_x[16] + nom_x[16];
   out_3449996468590894027[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7874595368040487566) {
   out_7874595368040487566[0] = -nom_x[0] + true_x[0];
   out_7874595368040487566[1] = -nom_x[1] + true_x[1];
   out_7874595368040487566[2] = -nom_x[2] + true_x[2];
   out_7874595368040487566[3] = -nom_x[3] + true_x[3];
   out_7874595368040487566[4] = -nom_x[4] + true_x[4];
   out_7874595368040487566[5] = -nom_x[5] + true_x[5];
   out_7874595368040487566[6] = -nom_x[6] + true_x[6];
   out_7874595368040487566[7] = -nom_x[7] + true_x[7];
   out_7874595368040487566[8] = -nom_x[8] + true_x[8];
   out_7874595368040487566[9] = -nom_x[9] + true_x[9];
   out_7874595368040487566[10] = -nom_x[10] + true_x[10];
   out_7874595368040487566[11] = -nom_x[11] + true_x[11];
   out_7874595368040487566[12] = -nom_x[12] + true_x[12];
   out_7874595368040487566[13] = -nom_x[13] + true_x[13];
   out_7874595368040487566[14] = -nom_x[14] + true_x[14];
   out_7874595368040487566[15] = -nom_x[15] + true_x[15];
   out_7874595368040487566[16] = -nom_x[16] + true_x[16];
   out_7874595368040487566[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4593815408277664214) {
   out_4593815408277664214[0] = 1.0;
   out_4593815408277664214[1] = 0.0;
   out_4593815408277664214[2] = 0.0;
   out_4593815408277664214[3] = 0.0;
   out_4593815408277664214[4] = 0.0;
   out_4593815408277664214[5] = 0.0;
   out_4593815408277664214[6] = 0.0;
   out_4593815408277664214[7] = 0.0;
   out_4593815408277664214[8] = 0.0;
   out_4593815408277664214[9] = 0.0;
   out_4593815408277664214[10] = 0.0;
   out_4593815408277664214[11] = 0.0;
   out_4593815408277664214[12] = 0.0;
   out_4593815408277664214[13] = 0.0;
   out_4593815408277664214[14] = 0.0;
   out_4593815408277664214[15] = 0.0;
   out_4593815408277664214[16] = 0.0;
   out_4593815408277664214[17] = 0.0;
   out_4593815408277664214[18] = 0.0;
   out_4593815408277664214[19] = 1.0;
   out_4593815408277664214[20] = 0.0;
   out_4593815408277664214[21] = 0.0;
   out_4593815408277664214[22] = 0.0;
   out_4593815408277664214[23] = 0.0;
   out_4593815408277664214[24] = 0.0;
   out_4593815408277664214[25] = 0.0;
   out_4593815408277664214[26] = 0.0;
   out_4593815408277664214[27] = 0.0;
   out_4593815408277664214[28] = 0.0;
   out_4593815408277664214[29] = 0.0;
   out_4593815408277664214[30] = 0.0;
   out_4593815408277664214[31] = 0.0;
   out_4593815408277664214[32] = 0.0;
   out_4593815408277664214[33] = 0.0;
   out_4593815408277664214[34] = 0.0;
   out_4593815408277664214[35] = 0.0;
   out_4593815408277664214[36] = 0.0;
   out_4593815408277664214[37] = 0.0;
   out_4593815408277664214[38] = 1.0;
   out_4593815408277664214[39] = 0.0;
   out_4593815408277664214[40] = 0.0;
   out_4593815408277664214[41] = 0.0;
   out_4593815408277664214[42] = 0.0;
   out_4593815408277664214[43] = 0.0;
   out_4593815408277664214[44] = 0.0;
   out_4593815408277664214[45] = 0.0;
   out_4593815408277664214[46] = 0.0;
   out_4593815408277664214[47] = 0.0;
   out_4593815408277664214[48] = 0.0;
   out_4593815408277664214[49] = 0.0;
   out_4593815408277664214[50] = 0.0;
   out_4593815408277664214[51] = 0.0;
   out_4593815408277664214[52] = 0.0;
   out_4593815408277664214[53] = 0.0;
   out_4593815408277664214[54] = 0.0;
   out_4593815408277664214[55] = 0.0;
   out_4593815408277664214[56] = 0.0;
   out_4593815408277664214[57] = 1.0;
   out_4593815408277664214[58] = 0.0;
   out_4593815408277664214[59] = 0.0;
   out_4593815408277664214[60] = 0.0;
   out_4593815408277664214[61] = 0.0;
   out_4593815408277664214[62] = 0.0;
   out_4593815408277664214[63] = 0.0;
   out_4593815408277664214[64] = 0.0;
   out_4593815408277664214[65] = 0.0;
   out_4593815408277664214[66] = 0.0;
   out_4593815408277664214[67] = 0.0;
   out_4593815408277664214[68] = 0.0;
   out_4593815408277664214[69] = 0.0;
   out_4593815408277664214[70] = 0.0;
   out_4593815408277664214[71] = 0.0;
   out_4593815408277664214[72] = 0.0;
   out_4593815408277664214[73] = 0.0;
   out_4593815408277664214[74] = 0.0;
   out_4593815408277664214[75] = 0.0;
   out_4593815408277664214[76] = 1.0;
   out_4593815408277664214[77] = 0.0;
   out_4593815408277664214[78] = 0.0;
   out_4593815408277664214[79] = 0.0;
   out_4593815408277664214[80] = 0.0;
   out_4593815408277664214[81] = 0.0;
   out_4593815408277664214[82] = 0.0;
   out_4593815408277664214[83] = 0.0;
   out_4593815408277664214[84] = 0.0;
   out_4593815408277664214[85] = 0.0;
   out_4593815408277664214[86] = 0.0;
   out_4593815408277664214[87] = 0.0;
   out_4593815408277664214[88] = 0.0;
   out_4593815408277664214[89] = 0.0;
   out_4593815408277664214[90] = 0.0;
   out_4593815408277664214[91] = 0.0;
   out_4593815408277664214[92] = 0.0;
   out_4593815408277664214[93] = 0.0;
   out_4593815408277664214[94] = 0.0;
   out_4593815408277664214[95] = 1.0;
   out_4593815408277664214[96] = 0.0;
   out_4593815408277664214[97] = 0.0;
   out_4593815408277664214[98] = 0.0;
   out_4593815408277664214[99] = 0.0;
   out_4593815408277664214[100] = 0.0;
   out_4593815408277664214[101] = 0.0;
   out_4593815408277664214[102] = 0.0;
   out_4593815408277664214[103] = 0.0;
   out_4593815408277664214[104] = 0.0;
   out_4593815408277664214[105] = 0.0;
   out_4593815408277664214[106] = 0.0;
   out_4593815408277664214[107] = 0.0;
   out_4593815408277664214[108] = 0.0;
   out_4593815408277664214[109] = 0.0;
   out_4593815408277664214[110] = 0.0;
   out_4593815408277664214[111] = 0.0;
   out_4593815408277664214[112] = 0.0;
   out_4593815408277664214[113] = 0.0;
   out_4593815408277664214[114] = 1.0;
   out_4593815408277664214[115] = 0.0;
   out_4593815408277664214[116] = 0.0;
   out_4593815408277664214[117] = 0.0;
   out_4593815408277664214[118] = 0.0;
   out_4593815408277664214[119] = 0.0;
   out_4593815408277664214[120] = 0.0;
   out_4593815408277664214[121] = 0.0;
   out_4593815408277664214[122] = 0.0;
   out_4593815408277664214[123] = 0.0;
   out_4593815408277664214[124] = 0.0;
   out_4593815408277664214[125] = 0.0;
   out_4593815408277664214[126] = 0.0;
   out_4593815408277664214[127] = 0.0;
   out_4593815408277664214[128] = 0.0;
   out_4593815408277664214[129] = 0.0;
   out_4593815408277664214[130] = 0.0;
   out_4593815408277664214[131] = 0.0;
   out_4593815408277664214[132] = 0.0;
   out_4593815408277664214[133] = 1.0;
   out_4593815408277664214[134] = 0.0;
   out_4593815408277664214[135] = 0.0;
   out_4593815408277664214[136] = 0.0;
   out_4593815408277664214[137] = 0.0;
   out_4593815408277664214[138] = 0.0;
   out_4593815408277664214[139] = 0.0;
   out_4593815408277664214[140] = 0.0;
   out_4593815408277664214[141] = 0.0;
   out_4593815408277664214[142] = 0.0;
   out_4593815408277664214[143] = 0.0;
   out_4593815408277664214[144] = 0.0;
   out_4593815408277664214[145] = 0.0;
   out_4593815408277664214[146] = 0.0;
   out_4593815408277664214[147] = 0.0;
   out_4593815408277664214[148] = 0.0;
   out_4593815408277664214[149] = 0.0;
   out_4593815408277664214[150] = 0.0;
   out_4593815408277664214[151] = 0.0;
   out_4593815408277664214[152] = 1.0;
   out_4593815408277664214[153] = 0.0;
   out_4593815408277664214[154] = 0.0;
   out_4593815408277664214[155] = 0.0;
   out_4593815408277664214[156] = 0.0;
   out_4593815408277664214[157] = 0.0;
   out_4593815408277664214[158] = 0.0;
   out_4593815408277664214[159] = 0.0;
   out_4593815408277664214[160] = 0.0;
   out_4593815408277664214[161] = 0.0;
   out_4593815408277664214[162] = 0.0;
   out_4593815408277664214[163] = 0.0;
   out_4593815408277664214[164] = 0.0;
   out_4593815408277664214[165] = 0.0;
   out_4593815408277664214[166] = 0.0;
   out_4593815408277664214[167] = 0.0;
   out_4593815408277664214[168] = 0.0;
   out_4593815408277664214[169] = 0.0;
   out_4593815408277664214[170] = 0.0;
   out_4593815408277664214[171] = 1.0;
   out_4593815408277664214[172] = 0.0;
   out_4593815408277664214[173] = 0.0;
   out_4593815408277664214[174] = 0.0;
   out_4593815408277664214[175] = 0.0;
   out_4593815408277664214[176] = 0.0;
   out_4593815408277664214[177] = 0.0;
   out_4593815408277664214[178] = 0.0;
   out_4593815408277664214[179] = 0.0;
   out_4593815408277664214[180] = 0.0;
   out_4593815408277664214[181] = 0.0;
   out_4593815408277664214[182] = 0.0;
   out_4593815408277664214[183] = 0.0;
   out_4593815408277664214[184] = 0.0;
   out_4593815408277664214[185] = 0.0;
   out_4593815408277664214[186] = 0.0;
   out_4593815408277664214[187] = 0.0;
   out_4593815408277664214[188] = 0.0;
   out_4593815408277664214[189] = 0.0;
   out_4593815408277664214[190] = 1.0;
   out_4593815408277664214[191] = 0.0;
   out_4593815408277664214[192] = 0.0;
   out_4593815408277664214[193] = 0.0;
   out_4593815408277664214[194] = 0.0;
   out_4593815408277664214[195] = 0.0;
   out_4593815408277664214[196] = 0.0;
   out_4593815408277664214[197] = 0.0;
   out_4593815408277664214[198] = 0.0;
   out_4593815408277664214[199] = 0.0;
   out_4593815408277664214[200] = 0.0;
   out_4593815408277664214[201] = 0.0;
   out_4593815408277664214[202] = 0.0;
   out_4593815408277664214[203] = 0.0;
   out_4593815408277664214[204] = 0.0;
   out_4593815408277664214[205] = 0.0;
   out_4593815408277664214[206] = 0.0;
   out_4593815408277664214[207] = 0.0;
   out_4593815408277664214[208] = 0.0;
   out_4593815408277664214[209] = 1.0;
   out_4593815408277664214[210] = 0.0;
   out_4593815408277664214[211] = 0.0;
   out_4593815408277664214[212] = 0.0;
   out_4593815408277664214[213] = 0.0;
   out_4593815408277664214[214] = 0.0;
   out_4593815408277664214[215] = 0.0;
   out_4593815408277664214[216] = 0.0;
   out_4593815408277664214[217] = 0.0;
   out_4593815408277664214[218] = 0.0;
   out_4593815408277664214[219] = 0.0;
   out_4593815408277664214[220] = 0.0;
   out_4593815408277664214[221] = 0.0;
   out_4593815408277664214[222] = 0.0;
   out_4593815408277664214[223] = 0.0;
   out_4593815408277664214[224] = 0.0;
   out_4593815408277664214[225] = 0.0;
   out_4593815408277664214[226] = 0.0;
   out_4593815408277664214[227] = 0.0;
   out_4593815408277664214[228] = 1.0;
   out_4593815408277664214[229] = 0.0;
   out_4593815408277664214[230] = 0.0;
   out_4593815408277664214[231] = 0.0;
   out_4593815408277664214[232] = 0.0;
   out_4593815408277664214[233] = 0.0;
   out_4593815408277664214[234] = 0.0;
   out_4593815408277664214[235] = 0.0;
   out_4593815408277664214[236] = 0.0;
   out_4593815408277664214[237] = 0.0;
   out_4593815408277664214[238] = 0.0;
   out_4593815408277664214[239] = 0.0;
   out_4593815408277664214[240] = 0.0;
   out_4593815408277664214[241] = 0.0;
   out_4593815408277664214[242] = 0.0;
   out_4593815408277664214[243] = 0.0;
   out_4593815408277664214[244] = 0.0;
   out_4593815408277664214[245] = 0.0;
   out_4593815408277664214[246] = 0.0;
   out_4593815408277664214[247] = 1.0;
   out_4593815408277664214[248] = 0.0;
   out_4593815408277664214[249] = 0.0;
   out_4593815408277664214[250] = 0.0;
   out_4593815408277664214[251] = 0.0;
   out_4593815408277664214[252] = 0.0;
   out_4593815408277664214[253] = 0.0;
   out_4593815408277664214[254] = 0.0;
   out_4593815408277664214[255] = 0.0;
   out_4593815408277664214[256] = 0.0;
   out_4593815408277664214[257] = 0.0;
   out_4593815408277664214[258] = 0.0;
   out_4593815408277664214[259] = 0.0;
   out_4593815408277664214[260] = 0.0;
   out_4593815408277664214[261] = 0.0;
   out_4593815408277664214[262] = 0.0;
   out_4593815408277664214[263] = 0.0;
   out_4593815408277664214[264] = 0.0;
   out_4593815408277664214[265] = 0.0;
   out_4593815408277664214[266] = 1.0;
   out_4593815408277664214[267] = 0.0;
   out_4593815408277664214[268] = 0.0;
   out_4593815408277664214[269] = 0.0;
   out_4593815408277664214[270] = 0.0;
   out_4593815408277664214[271] = 0.0;
   out_4593815408277664214[272] = 0.0;
   out_4593815408277664214[273] = 0.0;
   out_4593815408277664214[274] = 0.0;
   out_4593815408277664214[275] = 0.0;
   out_4593815408277664214[276] = 0.0;
   out_4593815408277664214[277] = 0.0;
   out_4593815408277664214[278] = 0.0;
   out_4593815408277664214[279] = 0.0;
   out_4593815408277664214[280] = 0.0;
   out_4593815408277664214[281] = 0.0;
   out_4593815408277664214[282] = 0.0;
   out_4593815408277664214[283] = 0.0;
   out_4593815408277664214[284] = 0.0;
   out_4593815408277664214[285] = 1.0;
   out_4593815408277664214[286] = 0.0;
   out_4593815408277664214[287] = 0.0;
   out_4593815408277664214[288] = 0.0;
   out_4593815408277664214[289] = 0.0;
   out_4593815408277664214[290] = 0.0;
   out_4593815408277664214[291] = 0.0;
   out_4593815408277664214[292] = 0.0;
   out_4593815408277664214[293] = 0.0;
   out_4593815408277664214[294] = 0.0;
   out_4593815408277664214[295] = 0.0;
   out_4593815408277664214[296] = 0.0;
   out_4593815408277664214[297] = 0.0;
   out_4593815408277664214[298] = 0.0;
   out_4593815408277664214[299] = 0.0;
   out_4593815408277664214[300] = 0.0;
   out_4593815408277664214[301] = 0.0;
   out_4593815408277664214[302] = 0.0;
   out_4593815408277664214[303] = 0.0;
   out_4593815408277664214[304] = 1.0;
   out_4593815408277664214[305] = 0.0;
   out_4593815408277664214[306] = 0.0;
   out_4593815408277664214[307] = 0.0;
   out_4593815408277664214[308] = 0.0;
   out_4593815408277664214[309] = 0.0;
   out_4593815408277664214[310] = 0.0;
   out_4593815408277664214[311] = 0.0;
   out_4593815408277664214[312] = 0.0;
   out_4593815408277664214[313] = 0.0;
   out_4593815408277664214[314] = 0.0;
   out_4593815408277664214[315] = 0.0;
   out_4593815408277664214[316] = 0.0;
   out_4593815408277664214[317] = 0.0;
   out_4593815408277664214[318] = 0.0;
   out_4593815408277664214[319] = 0.0;
   out_4593815408277664214[320] = 0.0;
   out_4593815408277664214[321] = 0.0;
   out_4593815408277664214[322] = 0.0;
   out_4593815408277664214[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_566485010238946259) {
   out_566485010238946259[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_566485010238946259[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_566485010238946259[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_566485010238946259[3] = dt*state[12] + state[3];
   out_566485010238946259[4] = dt*state[13] + state[4];
   out_566485010238946259[5] = dt*state[14] + state[5];
   out_566485010238946259[6] = state[6];
   out_566485010238946259[7] = state[7];
   out_566485010238946259[8] = state[8];
   out_566485010238946259[9] = state[9];
   out_566485010238946259[10] = state[10];
   out_566485010238946259[11] = state[11];
   out_566485010238946259[12] = state[12];
   out_566485010238946259[13] = state[13];
   out_566485010238946259[14] = state[14];
   out_566485010238946259[15] = state[15];
   out_566485010238946259[16] = state[16];
   out_566485010238946259[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7531845028106630384) {
   out_7531845028106630384[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7531845028106630384[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7531845028106630384[2] = 0;
   out_7531845028106630384[3] = 0;
   out_7531845028106630384[4] = 0;
   out_7531845028106630384[5] = 0;
   out_7531845028106630384[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7531845028106630384[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7531845028106630384[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7531845028106630384[9] = 0;
   out_7531845028106630384[10] = 0;
   out_7531845028106630384[11] = 0;
   out_7531845028106630384[12] = 0;
   out_7531845028106630384[13] = 0;
   out_7531845028106630384[14] = 0;
   out_7531845028106630384[15] = 0;
   out_7531845028106630384[16] = 0;
   out_7531845028106630384[17] = 0;
   out_7531845028106630384[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7531845028106630384[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7531845028106630384[20] = 0;
   out_7531845028106630384[21] = 0;
   out_7531845028106630384[22] = 0;
   out_7531845028106630384[23] = 0;
   out_7531845028106630384[24] = 0;
   out_7531845028106630384[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7531845028106630384[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7531845028106630384[27] = 0;
   out_7531845028106630384[28] = 0;
   out_7531845028106630384[29] = 0;
   out_7531845028106630384[30] = 0;
   out_7531845028106630384[31] = 0;
   out_7531845028106630384[32] = 0;
   out_7531845028106630384[33] = 0;
   out_7531845028106630384[34] = 0;
   out_7531845028106630384[35] = 0;
   out_7531845028106630384[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7531845028106630384[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7531845028106630384[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7531845028106630384[39] = 0;
   out_7531845028106630384[40] = 0;
   out_7531845028106630384[41] = 0;
   out_7531845028106630384[42] = 0;
   out_7531845028106630384[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7531845028106630384[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7531845028106630384[45] = 0;
   out_7531845028106630384[46] = 0;
   out_7531845028106630384[47] = 0;
   out_7531845028106630384[48] = 0;
   out_7531845028106630384[49] = 0;
   out_7531845028106630384[50] = 0;
   out_7531845028106630384[51] = 0;
   out_7531845028106630384[52] = 0;
   out_7531845028106630384[53] = 0;
   out_7531845028106630384[54] = 0;
   out_7531845028106630384[55] = 0;
   out_7531845028106630384[56] = 0;
   out_7531845028106630384[57] = 1;
   out_7531845028106630384[58] = 0;
   out_7531845028106630384[59] = 0;
   out_7531845028106630384[60] = 0;
   out_7531845028106630384[61] = 0;
   out_7531845028106630384[62] = 0;
   out_7531845028106630384[63] = 0;
   out_7531845028106630384[64] = 0;
   out_7531845028106630384[65] = 0;
   out_7531845028106630384[66] = dt;
   out_7531845028106630384[67] = 0;
   out_7531845028106630384[68] = 0;
   out_7531845028106630384[69] = 0;
   out_7531845028106630384[70] = 0;
   out_7531845028106630384[71] = 0;
   out_7531845028106630384[72] = 0;
   out_7531845028106630384[73] = 0;
   out_7531845028106630384[74] = 0;
   out_7531845028106630384[75] = 0;
   out_7531845028106630384[76] = 1;
   out_7531845028106630384[77] = 0;
   out_7531845028106630384[78] = 0;
   out_7531845028106630384[79] = 0;
   out_7531845028106630384[80] = 0;
   out_7531845028106630384[81] = 0;
   out_7531845028106630384[82] = 0;
   out_7531845028106630384[83] = 0;
   out_7531845028106630384[84] = 0;
   out_7531845028106630384[85] = dt;
   out_7531845028106630384[86] = 0;
   out_7531845028106630384[87] = 0;
   out_7531845028106630384[88] = 0;
   out_7531845028106630384[89] = 0;
   out_7531845028106630384[90] = 0;
   out_7531845028106630384[91] = 0;
   out_7531845028106630384[92] = 0;
   out_7531845028106630384[93] = 0;
   out_7531845028106630384[94] = 0;
   out_7531845028106630384[95] = 1;
   out_7531845028106630384[96] = 0;
   out_7531845028106630384[97] = 0;
   out_7531845028106630384[98] = 0;
   out_7531845028106630384[99] = 0;
   out_7531845028106630384[100] = 0;
   out_7531845028106630384[101] = 0;
   out_7531845028106630384[102] = 0;
   out_7531845028106630384[103] = 0;
   out_7531845028106630384[104] = dt;
   out_7531845028106630384[105] = 0;
   out_7531845028106630384[106] = 0;
   out_7531845028106630384[107] = 0;
   out_7531845028106630384[108] = 0;
   out_7531845028106630384[109] = 0;
   out_7531845028106630384[110] = 0;
   out_7531845028106630384[111] = 0;
   out_7531845028106630384[112] = 0;
   out_7531845028106630384[113] = 0;
   out_7531845028106630384[114] = 1;
   out_7531845028106630384[115] = 0;
   out_7531845028106630384[116] = 0;
   out_7531845028106630384[117] = 0;
   out_7531845028106630384[118] = 0;
   out_7531845028106630384[119] = 0;
   out_7531845028106630384[120] = 0;
   out_7531845028106630384[121] = 0;
   out_7531845028106630384[122] = 0;
   out_7531845028106630384[123] = 0;
   out_7531845028106630384[124] = 0;
   out_7531845028106630384[125] = 0;
   out_7531845028106630384[126] = 0;
   out_7531845028106630384[127] = 0;
   out_7531845028106630384[128] = 0;
   out_7531845028106630384[129] = 0;
   out_7531845028106630384[130] = 0;
   out_7531845028106630384[131] = 0;
   out_7531845028106630384[132] = 0;
   out_7531845028106630384[133] = 1;
   out_7531845028106630384[134] = 0;
   out_7531845028106630384[135] = 0;
   out_7531845028106630384[136] = 0;
   out_7531845028106630384[137] = 0;
   out_7531845028106630384[138] = 0;
   out_7531845028106630384[139] = 0;
   out_7531845028106630384[140] = 0;
   out_7531845028106630384[141] = 0;
   out_7531845028106630384[142] = 0;
   out_7531845028106630384[143] = 0;
   out_7531845028106630384[144] = 0;
   out_7531845028106630384[145] = 0;
   out_7531845028106630384[146] = 0;
   out_7531845028106630384[147] = 0;
   out_7531845028106630384[148] = 0;
   out_7531845028106630384[149] = 0;
   out_7531845028106630384[150] = 0;
   out_7531845028106630384[151] = 0;
   out_7531845028106630384[152] = 1;
   out_7531845028106630384[153] = 0;
   out_7531845028106630384[154] = 0;
   out_7531845028106630384[155] = 0;
   out_7531845028106630384[156] = 0;
   out_7531845028106630384[157] = 0;
   out_7531845028106630384[158] = 0;
   out_7531845028106630384[159] = 0;
   out_7531845028106630384[160] = 0;
   out_7531845028106630384[161] = 0;
   out_7531845028106630384[162] = 0;
   out_7531845028106630384[163] = 0;
   out_7531845028106630384[164] = 0;
   out_7531845028106630384[165] = 0;
   out_7531845028106630384[166] = 0;
   out_7531845028106630384[167] = 0;
   out_7531845028106630384[168] = 0;
   out_7531845028106630384[169] = 0;
   out_7531845028106630384[170] = 0;
   out_7531845028106630384[171] = 1;
   out_7531845028106630384[172] = 0;
   out_7531845028106630384[173] = 0;
   out_7531845028106630384[174] = 0;
   out_7531845028106630384[175] = 0;
   out_7531845028106630384[176] = 0;
   out_7531845028106630384[177] = 0;
   out_7531845028106630384[178] = 0;
   out_7531845028106630384[179] = 0;
   out_7531845028106630384[180] = 0;
   out_7531845028106630384[181] = 0;
   out_7531845028106630384[182] = 0;
   out_7531845028106630384[183] = 0;
   out_7531845028106630384[184] = 0;
   out_7531845028106630384[185] = 0;
   out_7531845028106630384[186] = 0;
   out_7531845028106630384[187] = 0;
   out_7531845028106630384[188] = 0;
   out_7531845028106630384[189] = 0;
   out_7531845028106630384[190] = 1;
   out_7531845028106630384[191] = 0;
   out_7531845028106630384[192] = 0;
   out_7531845028106630384[193] = 0;
   out_7531845028106630384[194] = 0;
   out_7531845028106630384[195] = 0;
   out_7531845028106630384[196] = 0;
   out_7531845028106630384[197] = 0;
   out_7531845028106630384[198] = 0;
   out_7531845028106630384[199] = 0;
   out_7531845028106630384[200] = 0;
   out_7531845028106630384[201] = 0;
   out_7531845028106630384[202] = 0;
   out_7531845028106630384[203] = 0;
   out_7531845028106630384[204] = 0;
   out_7531845028106630384[205] = 0;
   out_7531845028106630384[206] = 0;
   out_7531845028106630384[207] = 0;
   out_7531845028106630384[208] = 0;
   out_7531845028106630384[209] = 1;
   out_7531845028106630384[210] = 0;
   out_7531845028106630384[211] = 0;
   out_7531845028106630384[212] = 0;
   out_7531845028106630384[213] = 0;
   out_7531845028106630384[214] = 0;
   out_7531845028106630384[215] = 0;
   out_7531845028106630384[216] = 0;
   out_7531845028106630384[217] = 0;
   out_7531845028106630384[218] = 0;
   out_7531845028106630384[219] = 0;
   out_7531845028106630384[220] = 0;
   out_7531845028106630384[221] = 0;
   out_7531845028106630384[222] = 0;
   out_7531845028106630384[223] = 0;
   out_7531845028106630384[224] = 0;
   out_7531845028106630384[225] = 0;
   out_7531845028106630384[226] = 0;
   out_7531845028106630384[227] = 0;
   out_7531845028106630384[228] = 1;
   out_7531845028106630384[229] = 0;
   out_7531845028106630384[230] = 0;
   out_7531845028106630384[231] = 0;
   out_7531845028106630384[232] = 0;
   out_7531845028106630384[233] = 0;
   out_7531845028106630384[234] = 0;
   out_7531845028106630384[235] = 0;
   out_7531845028106630384[236] = 0;
   out_7531845028106630384[237] = 0;
   out_7531845028106630384[238] = 0;
   out_7531845028106630384[239] = 0;
   out_7531845028106630384[240] = 0;
   out_7531845028106630384[241] = 0;
   out_7531845028106630384[242] = 0;
   out_7531845028106630384[243] = 0;
   out_7531845028106630384[244] = 0;
   out_7531845028106630384[245] = 0;
   out_7531845028106630384[246] = 0;
   out_7531845028106630384[247] = 1;
   out_7531845028106630384[248] = 0;
   out_7531845028106630384[249] = 0;
   out_7531845028106630384[250] = 0;
   out_7531845028106630384[251] = 0;
   out_7531845028106630384[252] = 0;
   out_7531845028106630384[253] = 0;
   out_7531845028106630384[254] = 0;
   out_7531845028106630384[255] = 0;
   out_7531845028106630384[256] = 0;
   out_7531845028106630384[257] = 0;
   out_7531845028106630384[258] = 0;
   out_7531845028106630384[259] = 0;
   out_7531845028106630384[260] = 0;
   out_7531845028106630384[261] = 0;
   out_7531845028106630384[262] = 0;
   out_7531845028106630384[263] = 0;
   out_7531845028106630384[264] = 0;
   out_7531845028106630384[265] = 0;
   out_7531845028106630384[266] = 1;
   out_7531845028106630384[267] = 0;
   out_7531845028106630384[268] = 0;
   out_7531845028106630384[269] = 0;
   out_7531845028106630384[270] = 0;
   out_7531845028106630384[271] = 0;
   out_7531845028106630384[272] = 0;
   out_7531845028106630384[273] = 0;
   out_7531845028106630384[274] = 0;
   out_7531845028106630384[275] = 0;
   out_7531845028106630384[276] = 0;
   out_7531845028106630384[277] = 0;
   out_7531845028106630384[278] = 0;
   out_7531845028106630384[279] = 0;
   out_7531845028106630384[280] = 0;
   out_7531845028106630384[281] = 0;
   out_7531845028106630384[282] = 0;
   out_7531845028106630384[283] = 0;
   out_7531845028106630384[284] = 0;
   out_7531845028106630384[285] = 1;
   out_7531845028106630384[286] = 0;
   out_7531845028106630384[287] = 0;
   out_7531845028106630384[288] = 0;
   out_7531845028106630384[289] = 0;
   out_7531845028106630384[290] = 0;
   out_7531845028106630384[291] = 0;
   out_7531845028106630384[292] = 0;
   out_7531845028106630384[293] = 0;
   out_7531845028106630384[294] = 0;
   out_7531845028106630384[295] = 0;
   out_7531845028106630384[296] = 0;
   out_7531845028106630384[297] = 0;
   out_7531845028106630384[298] = 0;
   out_7531845028106630384[299] = 0;
   out_7531845028106630384[300] = 0;
   out_7531845028106630384[301] = 0;
   out_7531845028106630384[302] = 0;
   out_7531845028106630384[303] = 0;
   out_7531845028106630384[304] = 1;
   out_7531845028106630384[305] = 0;
   out_7531845028106630384[306] = 0;
   out_7531845028106630384[307] = 0;
   out_7531845028106630384[308] = 0;
   out_7531845028106630384[309] = 0;
   out_7531845028106630384[310] = 0;
   out_7531845028106630384[311] = 0;
   out_7531845028106630384[312] = 0;
   out_7531845028106630384[313] = 0;
   out_7531845028106630384[314] = 0;
   out_7531845028106630384[315] = 0;
   out_7531845028106630384[316] = 0;
   out_7531845028106630384[317] = 0;
   out_7531845028106630384[318] = 0;
   out_7531845028106630384[319] = 0;
   out_7531845028106630384[320] = 0;
   out_7531845028106630384[321] = 0;
   out_7531845028106630384[322] = 0;
   out_7531845028106630384[323] = 1;
}
void h_4(double *state, double *unused, double *out_3455784803015522270) {
   out_3455784803015522270[0] = state[6] + state[9];
   out_3455784803015522270[1] = state[7] + state[10];
   out_3455784803015522270[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1319593329486714961) {
   out_1319593329486714961[0] = 0;
   out_1319593329486714961[1] = 0;
   out_1319593329486714961[2] = 0;
   out_1319593329486714961[3] = 0;
   out_1319593329486714961[4] = 0;
   out_1319593329486714961[5] = 0;
   out_1319593329486714961[6] = 1;
   out_1319593329486714961[7] = 0;
   out_1319593329486714961[8] = 0;
   out_1319593329486714961[9] = 1;
   out_1319593329486714961[10] = 0;
   out_1319593329486714961[11] = 0;
   out_1319593329486714961[12] = 0;
   out_1319593329486714961[13] = 0;
   out_1319593329486714961[14] = 0;
   out_1319593329486714961[15] = 0;
   out_1319593329486714961[16] = 0;
   out_1319593329486714961[17] = 0;
   out_1319593329486714961[18] = 0;
   out_1319593329486714961[19] = 0;
   out_1319593329486714961[20] = 0;
   out_1319593329486714961[21] = 0;
   out_1319593329486714961[22] = 0;
   out_1319593329486714961[23] = 0;
   out_1319593329486714961[24] = 0;
   out_1319593329486714961[25] = 1;
   out_1319593329486714961[26] = 0;
   out_1319593329486714961[27] = 0;
   out_1319593329486714961[28] = 1;
   out_1319593329486714961[29] = 0;
   out_1319593329486714961[30] = 0;
   out_1319593329486714961[31] = 0;
   out_1319593329486714961[32] = 0;
   out_1319593329486714961[33] = 0;
   out_1319593329486714961[34] = 0;
   out_1319593329486714961[35] = 0;
   out_1319593329486714961[36] = 0;
   out_1319593329486714961[37] = 0;
   out_1319593329486714961[38] = 0;
   out_1319593329486714961[39] = 0;
   out_1319593329486714961[40] = 0;
   out_1319593329486714961[41] = 0;
   out_1319593329486714961[42] = 0;
   out_1319593329486714961[43] = 0;
   out_1319593329486714961[44] = 1;
   out_1319593329486714961[45] = 0;
   out_1319593329486714961[46] = 0;
   out_1319593329486714961[47] = 1;
   out_1319593329486714961[48] = 0;
   out_1319593329486714961[49] = 0;
   out_1319593329486714961[50] = 0;
   out_1319593329486714961[51] = 0;
   out_1319593329486714961[52] = 0;
   out_1319593329486714961[53] = 0;
}
void h_10(double *state, double *unused, double *out_5113294115198277749) {
   out_5113294115198277749[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5113294115198277749[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5113294115198277749[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2290395498107012396) {
   out_2290395498107012396[0] = 0;
   out_2290395498107012396[1] = 9.8100000000000005*cos(state[1]);
   out_2290395498107012396[2] = 0;
   out_2290395498107012396[3] = 0;
   out_2290395498107012396[4] = -state[8];
   out_2290395498107012396[5] = state[7];
   out_2290395498107012396[6] = 0;
   out_2290395498107012396[7] = state[5];
   out_2290395498107012396[8] = -state[4];
   out_2290395498107012396[9] = 0;
   out_2290395498107012396[10] = 0;
   out_2290395498107012396[11] = 0;
   out_2290395498107012396[12] = 1;
   out_2290395498107012396[13] = 0;
   out_2290395498107012396[14] = 0;
   out_2290395498107012396[15] = 1;
   out_2290395498107012396[16] = 0;
   out_2290395498107012396[17] = 0;
   out_2290395498107012396[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2290395498107012396[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2290395498107012396[20] = 0;
   out_2290395498107012396[21] = state[8];
   out_2290395498107012396[22] = 0;
   out_2290395498107012396[23] = -state[6];
   out_2290395498107012396[24] = -state[5];
   out_2290395498107012396[25] = 0;
   out_2290395498107012396[26] = state[3];
   out_2290395498107012396[27] = 0;
   out_2290395498107012396[28] = 0;
   out_2290395498107012396[29] = 0;
   out_2290395498107012396[30] = 0;
   out_2290395498107012396[31] = 1;
   out_2290395498107012396[32] = 0;
   out_2290395498107012396[33] = 0;
   out_2290395498107012396[34] = 1;
   out_2290395498107012396[35] = 0;
   out_2290395498107012396[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2290395498107012396[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2290395498107012396[38] = 0;
   out_2290395498107012396[39] = -state[7];
   out_2290395498107012396[40] = state[6];
   out_2290395498107012396[41] = 0;
   out_2290395498107012396[42] = state[4];
   out_2290395498107012396[43] = -state[3];
   out_2290395498107012396[44] = 0;
   out_2290395498107012396[45] = 0;
   out_2290395498107012396[46] = 0;
   out_2290395498107012396[47] = 0;
   out_2290395498107012396[48] = 0;
   out_2290395498107012396[49] = 0;
   out_2290395498107012396[50] = 1;
   out_2290395498107012396[51] = 0;
   out_2290395498107012396[52] = 0;
   out_2290395498107012396[53] = 1;
}
void h_13(double *state, double *unused, double *out_4729149208624599834) {
   out_4729149208624599834[0] = state[3];
   out_4729149208624599834[1] = state[4];
   out_4729149208624599834[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8930224537803415890) {
   out_8930224537803415890[0] = 0;
   out_8930224537803415890[1] = 0;
   out_8930224537803415890[2] = 0;
   out_8930224537803415890[3] = 1;
   out_8930224537803415890[4] = 0;
   out_8930224537803415890[5] = 0;
   out_8930224537803415890[6] = 0;
   out_8930224537803415890[7] = 0;
   out_8930224537803415890[8] = 0;
   out_8930224537803415890[9] = 0;
   out_8930224537803415890[10] = 0;
   out_8930224537803415890[11] = 0;
   out_8930224537803415890[12] = 0;
   out_8930224537803415890[13] = 0;
   out_8930224537803415890[14] = 0;
   out_8930224537803415890[15] = 0;
   out_8930224537803415890[16] = 0;
   out_8930224537803415890[17] = 0;
   out_8930224537803415890[18] = 0;
   out_8930224537803415890[19] = 0;
   out_8930224537803415890[20] = 0;
   out_8930224537803415890[21] = 0;
   out_8930224537803415890[22] = 1;
   out_8930224537803415890[23] = 0;
   out_8930224537803415890[24] = 0;
   out_8930224537803415890[25] = 0;
   out_8930224537803415890[26] = 0;
   out_8930224537803415890[27] = 0;
   out_8930224537803415890[28] = 0;
   out_8930224537803415890[29] = 0;
   out_8930224537803415890[30] = 0;
   out_8930224537803415890[31] = 0;
   out_8930224537803415890[32] = 0;
   out_8930224537803415890[33] = 0;
   out_8930224537803415890[34] = 0;
   out_8930224537803415890[35] = 0;
   out_8930224537803415890[36] = 0;
   out_8930224537803415890[37] = 0;
   out_8930224537803415890[38] = 0;
   out_8930224537803415890[39] = 0;
   out_8930224537803415890[40] = 0;
   out_8930224537803415890[41] = 1;
   out_8930224537803415890[42] = 0;
   out_8930224537803415890[43] = 0;
   out_8930224537803415890[44] = 0;
   out_8930224537803415890[45] = 0;
   out_8930224537803415890[46] = 0;
   out_8930224537803415890[47] = 0;
   out_8930224537803415890[48] = 0;
   out_8930224537803415890[49] = 0;
   out_8930224537803415890[50] = 0;
   out_8930224537803415890[51] = 0;
   out_8930224537803415890[52] = 0;
   out_8930224537803415890[53] = 0;
}
void h_14(double *state, double *unused, double *out_491513305624316390) {
   out_491513305624316390[0] = state[6];
   out_491513305624316390[1] = state[7];
   out_491513305624316390[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5282834185826199490) {
   out_5282834185826199490[0] = 0;
   out_5282834185826199490[1] = 0;
   out_5282834185826199490[2] = 0;
   out_5282834185826199490[3] = 0;
   out_5282834185826199490[4] = 0;
   out_5282834185826199490[5] = 0;
   out_5282834185826199490[6] = 1;
   out_5282834185826199490[7] = 0;
   out_5282834185826199490[8] = 0;
   out_5282834185826199490[9] = 0;
   out_5282834185826199490[10] = 0;
   out_5282834185826199490[11] = 0;
   out_5282834185826199490[12] = 0;
   out_5282834185826199490[13] = 0;
   out_5282834185826199490[14] = 0;
   out_5282834185826199490[15] = 0;
   out_5282834185826199490[16] = 0;
   out_5282834185826199490[17] = 0;
   out_5282834185826199490[18] = 0;
   out_5282834185826199490[19] = 0;
   out_5282834185826199490[20] = 0;
   out_5282834185826199490[21] = 0;
   out_5282834185826199490[22] = 0;
   out_5282834185826199490[23] = 0;
   out_5282834185826199490[24] = 0;
   out_5282834185826199490[25] = 1;
   out_5282834185826199490[26] = 0;
   out_5282834185826199490[27] = 0;
   out_5282834185826199490[28] = 0;
   out_5282834185826199490[29] = 0;
   out_5282834185826199490[30] = 0;
   out_5282834185826199490[31] = 0;
   out_5282834185826199490[32] = 0;
   out_5282834185826199490[33] = 0;
   out_5282834185826199490[34] = 0;
   out_5282834185826199490[35] = 0;
   out_5282834185826199490[36] = 0;
   out_5282834185826199490[37] = 0;
   out_5282834185826199490[38] = 0;
   out_5282834185826199490[39] = 0;
   out_5282834185826199490[40] = 0;
   out_5282834185826199490[41] = 0;
   out_5282834185826199490[42] = 0;
   out_5282834185826199490[43] = 0;
   out_5282834185826199490[44] = 1;
   out_5282834185826199490[45] = 0;
   out_5282834185826199490[46] = 0;
   out_5282834185826199490[47] = 0;
   out_5282834185826199490[48] = 0;
   out_5282834185826199490[49] = 0;
   out_5282834185826199490[50] = 0;
   out_5282834185826199490[51] = 0;
   out_5282834185826199490[52] = 0;
   out_5282834185826199490[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3449996468590894027) {
  err_fun(nom_x, delta_x, out_3449996468590894027);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7874595368040487566) {
  inv_err_fun(nom_x, true_x, out_7874595368040487566);
}
void pose_H_mod_fun(double *state, double *out_4593815408277664214) {
  H_mod_fun(state, out_4593815408277664214);
}
void pose_f_fun(double *state, double dt, double *out_566485010238946259) {
  f_fun(state,  dt, out_566485010238946259);
}
void pose_F_fun(double *state, double dt, double *out_7531845028106630384) {
  F_fun(state,  dt, out_7531845028106630384);
}
void pose_h_4(double *state, double *unused, double *out_3455784803015522270) {
  h_4(state, unused, out_3455784803015522270);
}
void pose_H_4(double *state, double *unused, double *out_1319593329486714961) {
  H_4(state, unused, out_1319593329486714961);
}
void pose_h_10(double *state, double *unused, double *out_5113294115198277749) {
  h_10(state, unused, out_5113294115198277749);
}
void pose_H_10(double *state, double *unused, double *out_2290395498107012396) {
  H_10(state, unused, out_2290395498107012396);
}
void pose_h_13(double *state, double *unused, double *out_4729149208624599834) {
  h_13(state, unused, out_4729149208624599834);
}
void pose_H_13(double *state, double *unused, double *out_8930224537803415890) {
  H_13(state, unused, out_8930224537803415890);
}
void pose_h_14(double *state, double *unused, double *out_491513305624316390) {
  h_14(state, unused, out_491513305624316390);
}
void pose_H_14(double *state, double *unused, double *out_5282834185826199490) {
  H_14(state, unused, out_5282834185826199490);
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
