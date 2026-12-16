#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_9208787192714136911) {
   out_9208787192714136911[0] = delta_x[0] + nom_x[0];
   out_9208787192714136911[1] = delta_x[1] + nom_x[1];
   out_9208787192714136911[2] = delta_x[2] + nom_x[2];
   out_9208787192714136911[3] = delta_x[3] + nom_x[3];
   out_9208787192714136911[4] = delta_x[4] + nom_x[4];
   out_9208787192714136911[5] = delta_x[5] + nom_x[5];
   out_9208787192714136911[6] = delta_x[6] + nom_x[6];
   out_9208787192714136911[7] = delta_x[7] + nom_x[7];
   out_9208787192714136911[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_83416897112270711) {
   out_83416897112270711[0] = -nom_x[0] + true_x[0];
   out_83416897112270711[1] = -nom_x[1] + true_x[1];
   out_83416897112270711[2] = -nom_x[2] + true_x[2];
   out_83416897112270711[3] = -nom_x[3] + true_x[3];
   out_83416897112270711[4] = -nom_x[4] + true_x[4];
   out_83416897112270711[5] = -nom_x[5] + true_x[5];
   out_83416897112270711[6] = -nom_x[6] + true_x[6];
   out_83416897112270711[7] = -nom_x[7] + true_x[7];
   out_83416897112270711[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7385840149201146271) {
   out_7385840149201146271[0] = 1.0;
   out_7385840149201146271[1] = 0.0;
   out_7385840149201146271[2] = 0.0;
   out_7385840149201146271[3] = 0.0;
   out_7385840149201146271[4] = 0.0;
   out_7385840149201146271[5] = 0.0;
   out_7385840149201146271[6] = 0.0;
   out_7385840149201146271[7] = 0.0;
   out_7385840149201146271[8] = 0.0;
   out_7385840149201146271[9] = 0.0;
   out_7385840149201146271[10] = 1.0;
   out_7385840149201146271[11] = 0.0;
   out_7385840149201146271[12] = 0.0;
   out_7385840149201146271[13] = 0.0;
   out_7385840149201146271[14] = 0.0;
   out_7385840149201146271[15] = 0.0;
   out_7385840149201146271[16] = 0.0;
   out_7385840149201146271[17] = 0.0;
   out_7385840149201146271[18] = 0.0;
   out_7385840149201146271[19] = 0.0;
   out_7385840149201146271[20] = 1.0;
   out_7385840149201146271[21] = 0.0;
   out_7385840149201146271[22] = 0.0;
   out_7385840149201146271[23] = 0.0;
   out_7385840149201146271[24] = 0.0;
   out_7385840149201146271[25] = 0.0;
   out_7385840149201146271[26] = 0.0;
   out_7385840149201146271[27] = 0.0;
   out_7385840149201146271[28] = 0.0;
   out_7385840149201146271[29] = 0.0;
   out_7385840149201146271[30] = 1.0;
   out_7385840149201146271[31] = 0.0;
   out_7385840149201146271[32] = 0.0;
   out_7385840149201146271[33] = 0.0;
   out_7385840149201146271[34] = 0.0;
   out_7385840149201146271[35] = 0.0;
   out_7385840149201146271[36] = 0.0;
   out_7385840149201146271[37] = 0.0;
   out_7385840149201146271[38] = 0.0;
   out_7385840149201146271[39] = 0.0;
   out_7385840149201146271[40] = 1.0;
   out_7385840149201146271[41] = 0.0;
   out_7385840149201146271[42] = 0.0;
   out_7385840149201146271[43] = 0.0;
   out_7385840149201146271[44] = 0.0;
   out_7385840149201146271[45] = 0.0;
   out_7385840149201146271[46] = 0.0;
   out_7385840149201146271[47] = 0.0;
   out_7385840149201146271[48] = 0.0;
   out_7385840149201146271[49] = 0.0;
   out_7385840149201146271[50] = 1.0;
   out_7385840149201146271[51] = 0.0;
   out_7385840149201146271[52] = 0.0;
   out_7385840149201146271[53] = 0.0;
   out_7385840149201146271[54] = 0.0;
   out_7385840149201146271[55] = 0.0;
   out_7385840149201146271[56] = 0.0;
   out_7385840149201146271[57] = 0.0;
   out_7385840149201146271[58] = 0.0;
   out_7385840149201146271[59] = 0.0;
   out_7385840149201146271[60] = 1.0;
   out_7385840149201146271[61] = 0.0;
   out_7385840149201146271[62] = 0.0;
   out_7385840149201146271[63] = 0.0;
   out_7385840149201146271[64] = 0.0;
   out_7385840149201146271[65] = 0.0;
   out_7385840149201146271[66] = 0.0;
   out_7385840149201146271[67] = 0.0;
   out_7385840149201146271[68] = 0.0;
   out_7385840149201146271[69] = 0.0;
   out_7385840149201146271[70] = 1.0;
   out_7385840149201146271[71] = 0.0;
   out_7385840149201146271[72] = 0.0;
   out_7385840149201146271[73] = 0.0;
   out_7385840149201146271[74] = 0.0;
   out_7385840149201146271[75] = 0.0;
   out_7385840149201146271[76] = 0.0;
   out_7385840149201146271[77] = 0.0;
   out_7385840149201146271[78] = 0.0;
   out_7385840149201146271[79] = 0.0;
   out_7385840149201146271[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_172643326734702986) {
   out_172643326734702986[0] = state[0];
   out_172643326734702986[1] = state[1];
   out_172643326734702986[2] = state[2];
   out_172643326734702986[3] = state[3];
   out_172643326734702986[4] = state[4];
   out_172643326734702986[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_172643326734702986[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_172643326734702986[7] = state[7];
   out_172643326734702986[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7013260315798474342) {
   out_7013260315798474342[0] = 1;
   out_7013260315798474342[1] = 0;
   out_7013260315798474342[2] = 0;
   out_7013260315798474342[3] = 0;
   out_7013260315798474342[4] = 0;
   out_7013260315798474342[5] = 0;
   out_7013260315798474342[6] = 0;
   out_7013260315798474342[7] = 0;
   out_7013260315798474342[8] = 0;
   out_7013260315798474342[9] = 0;
   out_7013260315798474342[10] = 1;
   out_7013260315798474342[11] = 0;
   out_7013260315798474342[12] = 0;
   out_7013260315798474342[13] = 0;
   out_7013260315798474342[14] = 0;
   out_7013260315798474342[15] = 0;
   out_7013260315798474342[16] = 0;
   out_7013260315798474342[17] = 0;
   out_7013260315798474342[18] = 0;
   out_7013260315798474342[19] = 0;
   out_7013260315798474342[20] = 1;
   out_7013260315798474342[21] = 0;
   out_7013260315798474342[22] = 0;
   out_7013260315798474342[23] = 0;
   out_7013260315798474342[24] = 0;
   out_7013260315798474342[25] = 0;
   out_7013260315798474342[26] = 0;
   out_7013260315798474342[27] = 0;
   out_7013260315798474342[28] = 0;
   out_7013260315798474342[29] = 0;
   out_7013260315798474342[30] = 1;
   out_7013260315798474342[31] = 0;
   out_7013260315798474342[32] = 0;
   out_7013260315798474342[33] = 0;
   out_7013260315798474342[34] = 0;
   out_7013260315798474342[35] = 0;
   out_7013260315798474342[36] = 0;
   out_7013260315798474342[37] = 0;
   out_7013260315798474342[38] = 0;
   out_7013260315798474342[39] = 0;
   out_7013260315798474342[40] = 1;
   out_7013260315798474342[41] = 0;
   out_7013260315798474342[42] = 0;
   out_7013260315798474342[43] = 0;
   out_7013260315798474342[44] = 0;
   out_7013260315798474342[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7013260315798474342[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7013260315798474342[47] = -dt*stiffness_front*state[0]/state[1];
   out_7013260315798474342[48] = -dt*stiffness_front*state[0]/state[1];
   out_7013260315798474342[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7013260315798474342[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7013260315798474342[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7013260315798474342[52] = dt*stiffness_front*state[0]/state[1];
   out_7013260315798474342[53] = -9.8100000000000005*dt;
   out_7013260315798474342[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7013260315798474342[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7013260315798474342[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7013260315798474342[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7013260315798474342[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7013260315798474342[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7013260315798474342[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7013260315798474342[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7013260315798474342[62] = 0;
   out_7013260315798474342[63] = 0;
   out_7013260315798474342[64] = 0;
   out_7013260315798474342[65] = 0;
   out_7013260315798474342[66] = 0;
   out_7013260315798474342[67] = 0;
   out_7013260315798474342[68] = 0;
   out_7013260315798474342[69] = 0;
   out_7013260315798474342[70] = 1;
   out_7013260315798474342[71] = 0;
   out_7013260315798474342[72] = 0;
   out_7013260315798474342[73] = 0;
   out_7013260315798474342[74] = 0;
   out_7013260315798474342[75] = 0;
   out_7013260315798474342[76] = 0;
   out_7013260315798474342[77] = 0;
   out_7013260315798474342[78] = 0;
   out_7013260315798474342[79] = 0;
   out_7013260315798474342[80] = 1;
}
void h_25(double *state, double *unused, double *out_3737395423338328963) {
   out_3737395423338328963[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7891174591401442983) {
   out_7891174591401442983[0] = 0;
   out_7891174591401442983[1] = 0;
   out_7891174591401442983[2] = 0;
   out_7891174591401442983[3] = 0;
   out_7891174591401442983[4] = 0;
   out_7891174591401442983[5] = 0;
   out_7891174591401442983[6] = 1;
   out_7891174591401442983[7] = 0;
   out_7891174591401442983[8] = 0;
}
void h_24(double *state, double *unused, double *out_103733241582052634) {
   out_103733241582052634[0] = state[4];
   out_103733241582052634[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3979997675716590532) {
   out_3979997675716590532[0] = 0;
   out_3979997675716590532[1] = 0;
   out_3979997675716590532[2] = 0;
   out_3979997675716590532[3] = 0;
   out_3979997675716590532[4] = 1;
   out_3979997675716590532[5] = 0;
   out_3979997675716590532[6] = 0;
   out_3979997675716590532[7] = 0;
   out_3979997675716590532[8] = 0;
   out_3979997675716590532[9] = 0;
   out_3979997675716590532[10] = 0;
   out_3979997675716590532[11] = 0;
   out_3979997675716590532[12] = 0;
   out_3979997675716590532[13] = 0;
   out_3979997675716590532[14] = 1;
   out_3979997675716590532[15] = 0;
   out_3979997675716590532[16] = 0;
   out_3979997675716590532[17] = 0;
}
void h_30(double *state, double *unused, double *out_6946083393550550212) {
   out_6946083393550550212[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3638879140816491878) {
   out_3638879140816491878[0] = 0;
   out_3638879140816491878[1] = 0;
   out_3638879140816491878[2] = 0;
   out_3638879140816491878[3] = 0;
   out_3638879140816491878[4] = 1;
   out_3638879140816491878[5] = 0;
   out_3638879140816491878[6] = 0;
   out_3638879140816491878[7] = 0;
   out_3638879140816491878[8] = 0;
}
void h_26(double *state, double *unused, double *out_703261779760784130) {
   out_703261779760784130[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7251043512547308032) {
   out_7251043512547308032[0] = 0;
   out_7251043512547308032[1] = 0;
   out_7251043512547308032[2] = 0;
   out_7251043512547308032[3] = 0;
   out_7251043512547308032[4] = 0;
   out_7251043512547308032[5] = 0;
   out_7251043512547308032[6] = 0;
   out_7251043512547308032[7] = 1;
   out_7251043512547308032[8] = 0;
}
void h_27(double *state, double *unused, double *out_6774181474782661648) {
   out_6774181474782661648[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5813642452616916789) {
   out_5813642452616916789[0] = 0;
   out_5813642452616916789[1] = 0;
   out_5813642452616916789[2] = 0;
   out_5813642452616916789[3] = 1;
   out_5813642452616916789[4] = 0;
   out_5813642452616916789[5] = 0;
   out_5813642452616916789[6] = 0;
   out_5813642452616916789[7] = 0;
   out_5813642452616916789[8] = 0;
}
void h_29(double *state, double *unused, double *out_6498987412498155759) {
   out_6498987412498155759[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3128647796502099694) {
   out_3128647796502099694[0] = 0;
   out_3128647796502099694[1] = 1;
   out_3128647796502099694[2] = 0;
   out_3128647796502099694[3] = 0;
   out_3128647796502099694[4] = 0;
   out_3128647796502099694[5] = 0;
   out_3128647796502099694[6] = 0;
   out_3128647796502099694[7] = 0;
   out_3128647796502099694[8] = 0;
}
void h_28(double *state, double *unused, double *out_7717691327684324083) {
   out_7717691327684324083[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8211046813571630268) {
   out_8211046813571630268[0] = 1;
   out_8211046813571630268[1] = 0;
   out_8211046813571630268[2] = 0;
   out_8211046813571630268[3] = 0;
   out_8211046813571630268[4] = 0;
   out_8211046813571630268[5] = 0;
   out_8211046813571630268[6] = 0;
   out_8211046813571630268[7] = 0;
   out_8211046813571630268[8] = 0;
}
void h_31(double *state, double *unused, double *out_8121520723894927490) {
   out_8121520723894927490[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7921820553278403411) {
   out_7921820553278403411[0] = 0;
   out_7921820553278403411[1] = 0;
   out_7921820553278403411[2] = 0;
   out_7921820553278403411[3] = 0;
   out_7921820553278403411[4] = 0;
   out_7921820553278403411[5] = 0;
   out_7921820553278403411[6] = 0;
   out_7921820553278403411[7] = 0;
   out_7921820553278403411[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_9208787192714136911) {
  err_fun(nom_x, delta_x, out_9208787192714136911);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_83416897112270711) {
  inv_err_fun(nom_x, true_x, out_83416897112270711);
}
void car_H_mod_fun(double *state, double *out_7385840149201146271) {
  H_mod_fun(state, out_7385840149201146271);
}
void car_f_fun(double *state, double dt, double *out_172643326734702986) {
  f_fun(state,  dt, out_172643326734702986);
}
void car_F_fun(double *state, double dt, double *out_7013260315798474342) {
  F_fun(state,  dt, out_7013260315798474342);
}
void car_h_25(double *state, double *unused, double *out_3737395423338328963) {
  h_25(state, unused, out_3737395423338328963);
}
void car_H_25(double *state, double *unused, double *out_7891174591401442983) {
  H_25(state, unused, out_7891174591401442983);
}
void car_h_24(double *state, double *unused, double *out_103733241582052634) {
  h_24(state, unused, out_103733241582052634);
}
void car_H_24(double *state, double *unused, double *out_3979997675716590532) {
  H_24(state, unused, out_3979997675716590532);
}
void car_h_30(double *state, double *unused, double *out_6946083393550550212) {
  h_30(state, unused, out_6946083393550550212);
}
void car_H_30(double *state, double *unused, double *out_3638879140816491878) {
  H_30(state, unused, out_3638879140816491878);
}
void car_h_26(double *state, double *unused, double *out_703261779760784130) {
  h_26(state, unused, out_703261779760784130);
}
void car_H_26(double *state, double *unused, double *out_7251043512547308032) {
  H_26(state, unused, out_7251043512547308032);
}
void car_h_27(double *state, double *unused, double *out_6774181474782661648) {
  h_27(state, unused, out_6774181474782661648);
}
void car_H_27(double *state, double *unused, double *out_5813642452616916789) {
  H_27(state, unused, out_5813642452616916789);
}
void car_h_29(double *state, double *unused, double *out_6498987412498155759) {
  h_29(state, unused, out_6498987412498155759);
}
void car_H_29(double *state, double *unused, double *out_3128647796502099694) {
  H_29(state, unused, out_3128647796502099694);
}
void car_h_28(double *state, double *unused, double *out_7717691327684324083) {
  h_28(state, unused, out_7717691327684324083);
}
void car_H_28(double *state, double *unused, double *out_8211046813571630268) {
  H_28(state, unused, out_8211046813571630268);
}
void car_h_31(double *state, double *unused, double *out_8121520723894927490) {
  h_31(state, unused, out_8121520723894927490);
}
void car_H_31(double *state, double *unused, double *out_7921820553278403411) {
  H_31(state, unused, out_7921820553278403411);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
