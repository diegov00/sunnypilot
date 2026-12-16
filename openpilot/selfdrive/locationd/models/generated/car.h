#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_9208787192714136911);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_83416897112270711);
void car_H_mod_fun(double *state, double *out_7385840149201146271);
void car_f_fun(double *state, double dt, double *out_172643326734702986);
void car_F_fun(double *state, double dt, double *out_7013260315798474342);
void car_h_25(double *state, double *unused, double *out_3737395423338328963);
void car_H_25(double *state, double *unused, double *out_7891174591401442983);
void car_h_24(double *state, double *unused, double *out_103733241582052634);
void car_H_24(double *state, double *unused, double *out_3979997675716590532);
void car_h_30(double *state, double *unused, double *out_6946083393550550212);
void car_H_30(double *state, double *unused, double *out_3638879140816491878);
void car_h_26(double *state, double *unused, double *out_703261779760784130);
void car_H_26(double *state, double *unused, double *out_7251043512547308032);
void car_h_27(double *state, double *unused, double *out_6774181474782661648);
void car_H_27(double *state, double *unused, double *out_5813642452616916789);
void car_h_29(double *state, double *unused, double *out_6498987412498155759);
void car_H_29(double *state, double *unused, double *out_3128647796502099694);
void car_h_28(double *state, double *unused, double *out_7717691327684324083);
void car_H_28(double *state, double *unused, double *out_8211046813571630268);
void car_h_31(double *state, double *unused, double *out_8121520723894927490);
void car_H_31(double *state, double *unused, double *out_7921820553278403411);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}