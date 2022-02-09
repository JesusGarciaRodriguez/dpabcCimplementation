#include <Dpabc.h>
#include "types_impl.h"
#include <stddef.h>

static int nattr=NATTRINI; //TODO Instead we could put an extra argument at keyGen (as keys are always used in other methods and have the number of attributes stored)
static ranGen *rng;

void changeNattr(int n){
    nattr=n;
}

void seedRng(char* seed,int n){
    if(rng!=NULL)
        rgFree(rng);
    rng=rgInit(seed,n);
}


void keyGen(secretKey ** sk, publicKey ** pk){
    secretKey * newsk;
    publicKey * newpk;
    *sk= malloc(sizeof(secretKey)+sizeof(Zp*[nattr]));
    newsk=*sk;
    newsk->x=zpRandom(rng);
    newsk->y_m=zpRandom(rng);
    newsk->y_epoch=zpRandom(rng);
    newsk->n=nattr;
    for(int i=0;i<nattr;i++)
        newsk->y[i]=zpRandom(rng);
    *pk= malloc(sizeof(publicKey)+sizeof(G1*[nattr]));
    newpk=*pk;
    newpk->vx=g1Generator();
    g1Mul(newpk->vx,newsk->x);
    newpk->vy_m=g1Generator();
    g1Mul(newpk->vy_m,newsk->y_m);
    newpk->vy_epoch=g1Generator();
    g1Mul(newpk->vy_epoch,newsk->y_epoch);
    newpk->n=nattr;
    for(int i=0;i<nattr;i++){
        newpk->vy[i]=g1Generator();
        g1Mul(newpk->vy[i],newsk->y[i]);
    }    
}




void freeStateData(){
    if(rng!=NULL)
        rgFree(rng);
}

