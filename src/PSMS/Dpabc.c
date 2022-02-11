#include <Dpabc.h>
#include "types_impl.h"
#include "Dpabc_utils.h"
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
    //Generate random Zp elements for the secret key sk.
    *sk= malloc(sizeof(secretKey)+sizeof(Zp*[nattr]));
    newsk=*sk;
    newsk->x=zpRandom(rng);
    newsk->y_m=zpRandom(rng);
    newsk->y_epoch=zpRandom(rng);
    newsk->n=nattr;
    for(int i=0;i<nattr;i++)
        newsk->y[i]=zpRandom(rng);
    //Generate the corresponding verification key through exponentiation of generator by the sk members.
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


publicKey* keyAggr(publicKey *pks[], int nkeys){
    //Error handling:Check sizes match for keys
    //Error handling: Check nkeys value
    size_t n=pks[0];
    Zp *t[n];
    publicKey * avk=malloc(sizeof(publicKey)+sizeof(G1*[n]));
    G1 *aux;
    //Generate t<-H1(Verification keys)
    hash1(pks,nkeys,t);
    // Multiplication+exponentiation of member X of the verification keys (Getting X member of Avk).
    avk->n=n;
    avk->vx=g1Copy(pks[0]->vx);
    g1Mul(avk->vx,t[0]);
    for(int i=1;i<nkeys;i++){
        g1CopyValue(aux,pks[i]->vx);  
        g1Mul(aux,t[i]);
        g1Add(avk->vx,aux);
    }
    // Multiplication+exponentiation of member Y_epoch of the verification keys (Getting Y_epoch member of Avk).
    avk->vy_epoch=g1Copy(pks[0]->vy_epoch);
    g1Mul(avk->vy_epoch,t[0]);
    for(int i=1;i<nkeys;i++){
        g1CopyValue(aux,pks[i]->vy_epoch);
        g1Mul(aux,t[i]);
        g1Add(avk->vy_epoch,aux);
    } 
    // Multiplication+exponentiation of member Y_m' of the verification keys (Getting Y_m' member of Avk).
    avk->vy_m=g1Copy(pks[0]->vy_m);
    g1Mul(avk->vy_m,t[0]);
    for(int i=1;i<nkeys;i++){
        g1CopyValue(aux,pks[i]->vy_m); 
        g1Mul(aux,t[i]);
        g1Add(avk->vy_m,aux);
    } 
    // Multiplication+exponentiation of members Y_i of the verification keys (Getting Y_i members of Avk).
    for(int j=0;j<n;j++){
        avk->vy[j]=g1Copy(pks[0]->vy[j]);
        g1Mul(avk->vy[j],t[0]);
        for(int i=1;i<nkeys;i++){
            g1CopyValue(aux,pks[i]->vy[j]);
            g1Mul(aux,t[i]);
            g1Add(avk->vy[j],aux);
        }
    }
    g1Free(aux);
    return avk;
}


signature* sign(secretKey *sk, Zp *epoch, Zp *attributes[]){
    //Error handling: Check attributes/key sizes
    signature *result=malloc(sizeof(signature));
    Zp *exp, *aux;
    size_t n=sk->n;
    //Obtain (m',h) <- H0(m)
    hash0(attributes,n,&result->mprime,&result->sigma1);
    //Generate exponent of third member of the signature sigma2
    exp=zpCopy(sk->x);
    aux=zpCopy(result->mprime);
    zpMul(aux,sk->y_m);
    zpAdd(exp,aux);
    zpCopyValue(aux,epoch);
    zpMul(aux,sk->y_epoch);
    zpAdd(exp,aux);
    for(int i=0;i<n;i++){
        zpCopyValue(aux,attributes[i]);
        zpMul(aux,sk->y[i]);
        zpAdd(exp,aux);
    }
    result->sigma2=g1Copy(result->sigma1);
    zpMul(result->sigma2,exp);
    zpFree(aux);
    zpFree(exp);
    return result;
}


signature* combine(publicKey *pks[], signature *signs[], int nkeys){

}


int verify(publicKey *pk, signature* sign, Zp *epoch, Zp *attributes[]){

}

zkToken* presentZkToken(publicKey * pk, signature *sign, Zp *epoch, Zp *attributes[], int *indexReveal, int nIndexReveal, char *message, int messageSize){

}

int verifyZkToken(zkToken *token, publicKey * pk, Zp *revealed[], int *indexReveal, int nReveal, char *message, int messageSize){

}




void freeStateData(){
    if(rng!=NULL)
        rgFree(rng);
}

