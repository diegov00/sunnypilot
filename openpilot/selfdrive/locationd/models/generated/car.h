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
void car_err_fun(double *nom_x, double *delta_x, double *out_5301583354835158242);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1388309974668228246);
void car_H_mod_fun(double *state, double *out_8652037945376596378);
void car_f_fun(double *state, double dt, double *out_6145286158335984685);
void car_F_fun(double *state, double dt, double *out_6131836350004976774);
void car_h_25(double *state, double *unused, double *out_2885023782806812242);
void car_H_25(double *state, double *unused, double *out_3297683168442925287);
void car_h_24(double *state, double *unused, double *out_6918104232779900327);
void car_H_24(double *state, double *unused, double *out_2827225686399586563);
void car_h_30(double *state, double *unused, double *out_7680447640148690189);
void car_H_30(double *state, double *unused, double *out_1230013161684682911);
void car_h_26(double *state, double *unused, double *out_4103727697992980566);
void car_H_26(double *state, double *unused, double *out_443820150431130937);
void car_h_27(double *state, double *unused, double *out_7886697050467657887);
void car_H_27(double *state, double *unused, double *out_993580909499260306);
void car_h_29(double *state, double *unused, double *out_123431793646985446);
void car_H_29(double *state, double *unused, double *out_719781817370290727);
void car_h_28(double *state, double *unused, double *out_5558373755581048084);
void car_H_28(double *state, double *unused, double *out_5802180834439821301);
void car_h_31(double *state, double *unused, double *out_4335655175435695409);
void car_H_31(double *state, double *unused, double *out_3328329130319885715);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}