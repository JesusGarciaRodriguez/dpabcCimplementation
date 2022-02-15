#ifndef TYPESPSMS_H
#define TYPESPSMS_H

#include <Zp.h>
#include <g1.h>
#include <g2.h>
#include <g3.h>
#include <stddef.h>

//TODO Maybe change size_t type to smaller (potentially reduce a bit memory usage), as it will never be a huge amount of attributes

struct secretKeyImpl{
    Zp *x;
    Zp *y_m;
    Zp *y_epoch;
    size_t n;   
    Zp *y[];
};

struct publicKeyImpl{
    G1 *vx;
    G1 *vy_m;
    G1 *vy_epoch;
    size_t n; 
    G1 *vy[];
};

struct signatureImpl{
    G2 *sigma1;
    G2 *sigma2;
    Zp *mprime;
};

struct zkTokenImpl{
    G2 *sigma1;
    G2 *sigma2;
    Zp *c;
    Zp *v_t;
    Zp *v_mprime;
    size_t n; 
    Zp *v_mj[];
};

#endif