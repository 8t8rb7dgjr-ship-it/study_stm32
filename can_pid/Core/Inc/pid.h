#ifndef __PID_H
#define __PID_H

typedef struct {
    float Kp, Ki, Kd;
    float set, fdb, err, last_err, integ, out;
    float out_max, integ_max;
} PID;

void  PID_Init(PID *p, float kp, float ki, float kd, float out_max, float integ_max);
float PID_Calc(PID *p, float fdb, float set, float dt);
void  PID_Clear(PID *p);

#endif
