#include "pid.h"

static float clampf(float v, float lim)
{
    if (v >  lim) return  lim;
    if (v < -lim) return -lim;
    return v;
}

void PID_Init(PID *p, float kp, float ki, float kd, float out_max, float integ_max)
{
    p->Kp = kp;  p->Ki = ki;  p->Kd = kd;
    p->out_max = out_max;  p->integ_max = integ_max;
    p->set = p->fdb = p->err = p->last_err = 0.0f;
    p->integ = p->out = 0.0f;
}

/* fdb=反馈，set=目标，dt=采样周期(秒)；返回已限幅的输出 */
float PID_Calc(PID *p, float fdb, float set, float dt)
{
    p->fdb = fdb;
    p->set = set;
    p->err = set - fdb;

    p->integ = clampf(p->integ + p->err * dt, p->integ_max);

    p->out = p->Kp * p->err
           + p->Ki * p->integ
           + p->Kd * (p->err - p->last_err) / dt;

    p->last_err = p->err;
    p->out = clampf(p->out, p->out_max);
    return p->out;
}

void PID_Clear(PID *p)
{
    p->err = p->last_err = 0.0f;
    p->integ = p->out = 0.0f;
}

