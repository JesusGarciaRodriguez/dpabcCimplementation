#include <Dpabc_types.h>
#include "types_impl.h"
#include <stdlib.h>

void dpabcPkFree(publicKey *pk){
    g1Free(pk->vx);
    g1Free(pk->vy_epoch);
    g1Free(pk->vy_m);
    for(int i=0;i<pk->n;i++)
        g1Free(pk->vy[i]);
    free(pk);
}


void dpabcSkFree(secretKey *sk){
    zpFree(sk->x);
    zpFree(sk->y_epoch);
    zpFree(sk->y_m);
    for(int i=0;i<sk->n;i++)
        zpFree(sk->y[i]);
    free(sk);
}


void dpabcSignFree(signature *sign){
    zpFree(sign->mprime);
    g2Free(sign->sigma1);
    g2Free(sign->sigma2);
    free(sign);
}


void dpabcZkFree(zkToken *zk){
    g2Free(zk->sigma1);
    g2Free(zk->sigma2);   
    zpFree(zk->c);
    zpFree(zk->v_t);
    zpFree(zk->v_mprime);
    for(int i=0;i<zk->n;i++)
        zpFree(zk->v_mj[i]);
    free(zk);
}