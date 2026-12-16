#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8635519336002336962);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5352004696616792866);
void pose_H_mod_fun(double *state, double *out_6086749793484546724);
void pose_f_fun(double *state, double dt, double *out_7028672168931993244);
void pose_F_fun(double *state, double dt, double *out_5068889405257621319);
void pose_h_4(double *state, double *unused, double *out_4565656887326881784);
void pose_H_4(double *state, double *unused, double *out_205118493095597494);
void pose_h_10(double *state, double *unused, double *out_4584103962542585077);
void pose_H_10(double *state, double *unused, double *out_6715797181738789362);
void pose_h_13(double *state, double *unused, double *out_5957847570730799675);
void pose_H_13(double *state, double *unused, double *out_3007155332236735307);
void pose_h_14(double *state, double *unused, double *out_6393540017913556500);
void pose_H_14(double *state, double *unused, double *out_3758122363243887035);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}