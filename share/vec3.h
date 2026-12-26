/*
 * Copyright (C) 2003 Robert Kooima
 *
 * NEVERBALL is  free software; you can redistribute  it and/or modify
 * it under the  terms of the GNU General  Public License as published
 * by the Free  Software Foundation; either version 2  of the License,
 * or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT  ANY  WARRANTY;  without   even  the  implied  warranty  of
 * MERCHANTABILITY or  FITNESS FOR A PARTICULAR PURPOSE.   See the GNU
 * General Public License for more details.
 */

#ifndef VEC_H
#define VEC_H

#include <math.h>

#define V_PI 3.1415927f

#define V_RAD(d) ((d) * V_PI / 180.f)
#define V_DEG(r) ((r) * 180.f / V_PI)

#define fsinf(a)      ((float) sin((double) (a)))
#define fcosf(a)      ((float) cos((double) (a)))
#define ftanf(a)      ((float) tan((double) (a)))
#define fabsf(a)      ((float) fabs((double) (a)))
#define fsqrtf(a)     ((float) sqrt((double) (a)))
#define fpowf(x,y)    ((float) pow((double) (x), (double) (y)))
#define fasinf(a)     ((float) asin((double) (a)))
#define facosf(a)     ((float) acos((double) (a)))
#define fmodf(x,y)    ((float) fmod((double) (x), (double) (y)))
#define fatan2f(x, y) ((float) atan2((double) (x), (double) (y)))

#define flerp(f0, f1, a) ((f0) + ((f1) - (f0)) * (a))

/*---------------------------------------------------------------------------*/

#define v_dot(u, v)  ((u)[0] * (v)[0] + (u)[1] * (v)[1] + (u)[2] * (v)[2])
#define v_len_f(u)   fsqrtf(v_dot(u, u))
#define v_len_d(u)   sqrt(v_dot(u, u))
#define v_len(u)     v_len_f(u)

#define v_cpy(u, v) do { \
    (u)[0] = (v)[0];     \
    (u)[1] = (v)[1];     \
    (u)[2] = (v)[2];     \
} while (0)

#define v_inv(u, v) do { \
    (u)[0] = -(v)[0];    \
    (u)[1] = -(v)[1];    \
    (u)[2] = -(v)[2];    \
} while (0)

#define v_scl(u, v, k) do { \
    (u)[0] = (v)[0] * (k);  \
    (u)[1] = (v)[1] * (k);  \
    (u)[2] = (v)[2] * (k);  \
} while (0)

#define v_add(u, v, w) do {   \
    (u)[0] = (v)[0] + (w)[0]; \
    (u)[1] = (v)[1] + (w)[1]; \
    (u)[2] = (v)[2] + (w)[2]; \
} while (0)

#define v_sub(u, v, w) do {   \
    (u)[0] = (v)[0] - (w)[0]; \
    (u)[1] = (v)[1] - (w)[1]; \
    (u)[2] = (v)[2] - (w)[2]; \
} while (0)

#define v_mid(u, v, w) do {           \
    (u)[0] = ((v)[0] + (w)[0]) / 2.f; \
    (u)[1] = ((v)[1] + (w)[1]) / 2.f; \
    (u)[2] = ((v)[2] + (w)[2]) / 2.f; \
} while (0)

#define v_mad(u, p, v, t) do {      \
    (u)[0] = (p)[0] + (v)[0] * (t); \
    (u)[1] = (p)[1] + (v)[1] * (t); \
    (u)[2] = (p)[2] + (v)[2] * (t); \
} while (0)

#define v_lerp(u, v, w, a) do {    \
    (u)[0] = flerp((v)[0], (w)[0], a); \
    (u)[1] = flerp((v)[1], (w)[1], a); \
    (u)[2] = flerp((v)[2], (w)[2], a); \
} while (0)

#define e_cpy(d, e) do {   \
    v_cpy((d)[0], (e)[0]); \
    v_cpy((d)[1], (e)[1]); \
    v_cpy((d)[2], (e)[2]); \
} while (0)

#define e_orthonrm(e) do {         \
    v_crs((e)[0], (e)[1], (e)[2]); \
    v_crs((e)[2], (e)[0], (e)[1]); \
    v_nrm((e)[0], (e)[0]);         \
    v_nrm((e)[1], (e)[1]);         \
    v_nrm((e)[2], (e)[2]);         \
} while (0)

#define e_lerp(c, d, e, a) do {        \
    v_lerp((c)[0], (d)[0], (e)[0], a); \
    v_lerp((c)[1], (d)[1], (e)[1], a); \
    v_lerp((c)[2], (d)[2], (e)[2], a); \
    e_orthonrm(c);                     \
} while (0)

/*---------------------------------------------------------------------------*/

void   v_nrm_f(float *, const float *);
void   v_nrm_d(double *, const double *);

#define v_nrm(u, v) v_nrm_f(u, v)

#define v_crs(u, v, w) do { \
    (u)[0] = (v)[1] * (w)[2] - (v)[2] * (w)[1]; \
    (u)[1] = (v)[2] * (w)[0] - (v)[0] * (w)[2]; \
    (u)[2] = (v)[0] * (w)[1] - (v)[1] * (w)[0]; \
} while (0)

void   m_cpy(float *, const float *);
void   m_xps(float *, const float *);

int    m_inv3d(double I[9], const double M[9]);

void   m_ident(float *);
void   m_basis(float *, const float e0[3],
                        const float e1[3],
                        const float e2[3]);
void   m_xlt(float *, const float *);
void   m_scl(float *, const float *);
void   m_rot(float *, const float *, float);
void   m_quat(float *, const float *);
void   m_bill(float *, const float *, const float *);

void   m_mult(float *, const float *, const float *);
void   m_pxfm(float *, const float *, const float *);
void   m_vxfm(float *, const float *, const float *);

void   m_vxfm3d(double v[3], const double M[9], const double w[3]);

/*---------------------------------------------------------------------------*/

#define q_dot(q, r) ((q)[0] * (r)[0] + v_dot((q) + 1, (r) + 1))
#define q_len(q)    fsqrtf(q_dot((q), (q)))

#define q_cpy(q, r) do { \
    (q)[0] = (r)[0];     \
    (q)[1] = (r)[1];     \
    (q)[2] = (r)[2];     \
    (q)[3] = (r)[3];     \
} while (0)

#define q_conj(q, r) do { \
    (q)[0] =  (r)[0];     \
    (q)[1] = -(r)[1];     \
    (q)[2] = -(r)[2];     \
    (q)[3] = -(r)[3];     \
} while (0)

void q_as_axisangle(const float q[4], float u[3], float *a);
void q_by_axisangle(float q[4], const float u[3], float a);

void q_nrm(float q[4], const float r[4]);
void q_mul(float q[4], const float a[4], const float b[4]);
void q_rot(float v[3], const float r[4], const float w[3]);

void q_euler(float v[3], const float q[4]);
void q_slerp(float q[4], const float a[4], const float b[4], float t);

/*---------------------------------------------------------------------------*/

struct vec3
{
    float x, y, z;
};

struct vec4
{
    float w, x, y, z;
};

/*---------------------------------------------------------------------------*/

#endif
