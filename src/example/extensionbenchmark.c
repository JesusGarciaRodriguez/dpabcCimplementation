#include <stdio.h>
#include <Zp.h>
#include <g1.h>
#include <g2.h>
#include <g3.h>
#include <pair.h>
#include <time.h>
#include <Dpabc.h>
#include "../../lib/pfecCwrapper/src/Miracl_BLS12381_64b/types.h"

#define NREPEATS 30
#define NWARM	30
#define USE_LOOKUP 1



static inline void pedersencommit(G1* res, G1* aux, G1* g, G1* h, Zp* x, Zp* z){
    g1CopyValue(res,g);
    g1CopyValue(aux,h);
    g1Mul(res,x);
    g1Mul(aux,z);
    g1Add(res,aux);
}

static inline void elGammal(G1* e1, G1* e2, G1* base, G1* pk, G1* x, Zp* z){
    g1CopyValue(e1,base);
    g1CopyValue(e2,pk);
    g1Mul(e1,z);
    g1Mul(e2,z);
    g1Add(e2,x);
}

long pseudoProveBench(int n, ranGen * rng){
    Zp *aux=zpRandom(rng);
    Zp *aux2=zpRandom(rng);
    G1 *g=g1Generator();
    G1 *h=g1Generator();
	char * scope="scope";
	int scopeLength=5;
    g1Mul(g,aux);
    zpRandomValue(rng,aux);
    g1Mul(h,aux);
    clock_t start_time,end_time;
    G1 *aux1g=g1Copy(g);
    G1 *aux2h=g1Copy(h);
	start_time=clock();
	for(int i=0;i<n;i++){
		pedersencommit(aux1g,aux2h,g,h,aux,aux2); //commitment
		G1* g=hashToG1(scope,scopeLength); //pseudonym
		g1Mul(g,aux);
		zpRandomValue(rng,aux);
		zpRandomValue(rng,aux2);
		pedersencommit(aux1g,aux2h,g,h,aux,aux2); //exponentiations/commitments for proofs
		g1Mul(g,aux);
		Zp * c=hashToZp(scope,scopeLength); //challenge
		zpMul(aux,aux2); //s_i
		zpAdd(aux,aux2);
		g1Free(g);
		zpFree(c);
	}
	end_time=clock();
    g1Free(g);
    g1Free(h);
    g1Free(aux1g);
    g1Free(aux2h);
    zpFree(aux);
    zpFree(aux2);
    return (long) end_time-start_time;
}

long pseudoVerfBench(int n, ranGen * rng){
	Zp *aux=zpRandom(rng);
    Zp *aux2=zpRandom(rng);
    G1 *g=g1Generator();
    G1 *h=g1Generator();
	char * scope="scope";
	int scopeLength=5;
    g1Mul(g,aux);
    zpRandomValue(rng,aux);
    g1Mul(h,aux);
    clock_t start_time,end_time;
    G1 *aux1g=g1Copy(g);
    G1 *aux2h=g1Copy(h);
	start_time=clock();
	for(int i=0;i<n;i++){
		G1* g=hashToG1(scope,scopeLength); //pseudonym
		pedersencommit(aux1g,aux2h,g,h,aux,aux2); //recompute ts
		g1Mul(g,aux);
		g1Add(g,aux1g);
		pedersencommit(aux1g,aux2h,aux1g,h,aux,aux2); 
		Zp * c=hashToZp(scope,scopeLength); //challenge
		g1Free(g);
		zpFree(c);
	}
	end_time=clock();
    g1Free(g);
    g1Free(h);
    g1Free(aux1g);
    g1Free(aux2h);
    zpFree(aux);
    zpFree(aux2);
    return (long) end_time-start_time;
}


long inspectionProveBench(int n, ranGen * rng){
    Zp *aux=zpRandom(rng);
    Zp *aux2=zpRandom(rng);
    G1 *g=g1Generator();
    G1 *h=g1Generator();
	char * serial=malloc(g1ByteSize()*sizeof(char));
    g1Mul(g,aux);
    zpRandomValue(rng,aux);
    g1Mul(h,aux);
    clock_t start_time,end_time;
    G1 *aux1g=g1Copy(g);
    G1 *aux2h=g1Copy(h);
	start_time=clock();
	for(int i=0;i<n;i++){
		zpRandomValue(rng,aux2);
		zpRandomValue(rng,aux);
		pedersencommit(aux1g,aux2h,g,h,aux,aux2); //commitment
		elGammal(aux1g,aux2h,g,h,aux1g,aux2);		  //ElGammal
		g1Mul(aux1g,aux2);
		pedersencommit(aux1g,aux2h,g,h,aux,aux2); //commitment
		elGammal(aux1g,aux2h,g,h,aux1g,aux2);		  //ElGammal
		g1Mul(aux1g,aux2);
		zpMul(aux,aux2); //s_i
		zpAdd(aux,aux2);
		zpMul(aux,aux2); 
		zpAdd(aux,aux2);
		zpMul(aux,aux2);
		zpAdd(aux,aux2);
		g1ToBytes(serial,aux1g);
		Zp * c=hashToZp(serial,g1ByteSize()); //challenge
		zpFree(c);
	}
	end_time=clock();
	free(serial);
    g1Free(g);
    g1Free(h);
    g1Free(aux1g);
    g1Free(aux2h);
    zpFree(aux);
    zpFree(aux2);
    return (long) end_time-start_time;
}

long inspectionVerfBench(int n, ranGen * rng){
    Zp *aux=zpRandom(rng);
    Zp *aux2=zpRandom(rng);
    G1 *g=g1Generator();
    G1 *h=g1Generator();
	char * serial=malloc(g1ByteSize()*sizeof(char));
    g1Mul(g,aux);
    zpRandomValue(rng,aux);
    g1Mul(h,aux);
    clock_t start_time,end_time;
    G1 *aux1g=g1Copy(g);
    G1 *aux2h=g1Copy(h);
	start_time=clock();
	for(int i=0;i<n;i++){
		pedersencommit(aux1g,aux2h,g,h,aux,aux2); //recompute t_v
		g1Mul(aux2h,aux);
		g1Add(aux1g,aux2h);	
		pedersencommit(aux1g,aux2h,g,h,aux,aux2); //recompute t_e1
		pedersencommit(aux1g,aux2h,g,h,aux,aux2); //recompute t_e2
		g1Mul(aux2h,aux);
		g1Add(aux1g,aux2h);	
		g1ToBytes(serial,aux1g);
		Zp * c=hashToZp(serial,g1ByteSize()); //challenge
		zpFree(c);
	}
	end_time=clock();
	free(serial);
    g1Free(g);
    g1Free(h);
    g1Free(aux1g);
    g1Free(aux2h);
    zpFree(aux);
    zpFree(aux2);
    return (long) end_time-start_time;
}


long* benchProveVerf(int n,ranGen* rng){
	clock_t start_time, end_time;
	long prove_time=0;
	long verify_time=0;
	int nkeys=2;
	int	nattr=n; 
    char * seed="SeedForBenchmarkBinary";
	char * msg="signedMessage";
	int msgLength=13;
	int seedLength=23;
	Zp **attributes=malloc(nattr*sizeof(Zp*));
	Zp **revealedAttr=malloc(nattr*sizeof(Zp*));
	publicKey **pks=malloc(nkeys*sizeof(publicKey*));
	publicKey *aggrKey;
	secretKey **sks=malloc(nkeys*sizeof(secretKey*));
	signature **partialSigns=malloc(nkeys*sizeof(signature*));
	signature *combinedSignature;
	zkToken* token;
	int nIndexReveal=2;
    int indexReveal[]={0,2};
	Zp *epoch=zpFromInt(12034);
    changeNattr(nattr);
	seedRng(seed,seedLength);
	for(int i=0;i<nattr;i++){
		attributes[i]=zpRandom(rng);
	}	
	for(int i=0;i<nIndexReveal;i++){
		revealedAttr[i]=attributes[indexReveal[i]];
	}	
	for(int i=0;i<nkeys;i++)
		keyGen(&(sks[i]),&(pks[i]));
	aggrKey=keyAggr((const publicKey **)pks,nkeys);
	for(int i=0;i<nkeys;i++)
		partialSigns[i]=sign(sks[i],epoch,(const Zp **)attributes);
	combinedSignature=combine((const publicKey **)pks,(const signature **)partialSigns,nkeys);
	for(int j=0;j<NWARM+NREPEATS;j++){
		start_time=clock();
		token=presentZkToken(aggrKey,combinedSignature,epoch,(const Zp **)attributes,indexReveal,nIndexReveal,msg,msgLength);
		//Mock extra computations for modified presentation (1 exp+mul + compute v_i)
		Zp * t=zpRandom(rng);
		G1 * g=g1Generator();
		g1Mul(g,t);
		g1Add(g,g);
		zpMul(t,t);
    	zpSub(t,t);
		//pseudo and inspection proofs
		pseudoProveBench(1,rng);
		inspectionProveBench(1,rng);
		end_time=clock();
		if(j>=NWARM){
			printf("p:%ld,",(end_time-start_time));
			prove_time+=(end_time-start_time);
		}	
		start_time=clock();
		verifyZkToken(token,aggrKey,epoch,revealedAttr,indexReveal,nIndexReveal,msg,msgLength);
		//Mock extra computations for modified verification (2 exp + 2 mul)
		g1Mul(g,t);
		g1Add(g,g);
		g1Mul(g,t);
		g1Add(g,g);
		zpFree(t);
		g1Free(g);
		//pseudo and inspection proofs
		pseudoVerfBench(1,rng);
		inspectionVerfBench(1,rng);
		end_time=clock();
		if(j>=NWARM){
			printf("v:%ld,",(end_time-start_time));
			verify_time+=(end_time-start_time);
		}		
		printf("\n",(end_time-start_time));
		dpabcZkFree(token);   
	}
	
	for(int i=0;i<nattr;i++)
		zpFree(attributes[i]);
	for(int i=0;i<nkeys;i++){
		dpabcPkFree(pks[i]);
		dpabcSkFree(sks[i]);
		dpabcSignFree(partialSigns[i]);
	}
	dpabcSignFree(combinedSignature);
	dpabcPkFree(aggrKey);
    zpFree(epoch);
	free(pks);
	free(attributes);
	free(sks);
	free(partialSigns);
	dpabcFreeStateData();
	long * result=malloc(2*sizeof(long));
	result[0]=prove_time;
	result[1]=verify_time;
	return result;
}



int main(int argc, char **argv) {
	int useLT=USE_LOOKUP;
	if(argc==2){
		useLT=atoi(argv[1]);
	}
	printf("Start benchmark for useLT value:%d\n",useLT);
    char bytes[]="SeedForbenchmarkingBiometricsPaper";
    ranGen *rng=rgInit(bytes,sizeof(bytes)/sizeof(bytes[0]));
	double resProveCred,resVerfCred;
    int n=4; //Number of components of the biometric template
	int bsize=256;
	Zp *aux=zpRandom(rng);
	G1 *g=g1Generator();
	G1 *h=g1Generator();
	g1Mul(g,aux);
	zpRandomValue(rng,aux);
	g1Mul(h,aux);
	printf("Bench Presentation\n");
	long * credResult=benchProveVerf(n,rng);
	resProveCred=(double) credResult[0]/ (NREPEATS*CLOCKS_PER_SEC);
	printf("Mean execution time in %f seconds\n",resProveCred); //TODO Maybe fix
	printf("Bench Verification\n");
	resVerfCred=(double) credResult[1]/ (NREPEATS*CLOCKS_PER_SEC);
	printf("Mean execution time in %f seconds\n",resVerfCred);

	rgFree(rng);
	g1Free(g);
	g1Free(h);
	zpFree(aux);	
    return 0;
}
