#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3449996468590894027);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7874595368040487566);
void pose_H_mod_fun(double *state, double *out_4593815408277664214);
void pose_f_fun(double *state, double dt, double *out_566485010238946259);
void pose_F_fun(double *state, double dt, double *out_7531845028106630384);
void pose_h_4(double *state, double *unused, double *out_3455784803015522270);
void pose_H_4(double *state, double *unused, double *out_1319593329486714961);
void pose_h_10(double *state, double *unused, double *out_5113294115198277749);
void pose_H_10(double *state, double *unused, double *out_2290395498107012396);
void pose_h_13(double *state, double *unused, double *out_4729149208624599834);
void pose_H_13(double *state, double *unused, double *out_8930224537803415890);
void pose_h_14(double *state, double *unused, double *out_491513305624316390);
void pose_H_14(double *state, double *unused, double *out_5282834185826199490);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}