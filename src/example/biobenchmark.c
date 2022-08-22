#include <stdio.h>
#include <Zp.h>
#include <g1.h>
#include <g2.h>
#include <g3.h>
#include <pair.h>
#include <time.h>
#include <Dpabc.h>
#include "../../lib/pfecCwrapper/src/Miracl_BLS12381_64b/types.h"

#define NREPEATS 20
#define NWARM	30
#define USE_LOOKUP 1



static inline void pedersencommit(G1* res, G1* aux, G1* g, G1* h, Zp* x, Zp* z){
    g1CopyValue(res,g);
    g1CopyValue(aux,h);
    g1Mul(res,x);
    g1Mul(aux,z);
    g1Add(res,aux);
}

static inline void pedersencommitLT(G1* res, G1* aux, G1** ltg, G1** lth, Zp* x, Zp* z){
    g1MulLookupWithoutAllocation(res,ltg,x);
    g1MulLookupWithoutAllocation(aux,lth,z);
    g1Add(res,aux);
}

static inline void pedersencommitLT1(G1* res, G1* aux, G1** lth, G1* y, Zp* x, Zp* z){
    g1CopyValue(aux,y);
    g1MulLookupWithoutAllocation(res,lth,x);
    g1Mul(aux,z);
    g1Add(res,aux);
}

long pedersenBenchmark(int n, ranGen * rng){
    Zp *aux=zpRandom(rng);
    Zp *aux2=zpRandom(rng);
    G1 *g=g1Generator();
    G1 *h=g1Generator();
    g1Mul(g,aux);
    zpRandomValue(rng,aux);
    g1Mul(h,aux);
    clock_t start_time,end_time;
    G1 *aux1g=g1Copy(g);
    G1 *aux2h=g1Copy(h);
	for(int j=0;j<NWARM+NREPEATS;j++){
		if(j==NWARM)
			start_time=clock();
		for(int i=0;i<n;i++){
        	pedersencommit(aux1g,aux2h,g,h,aux,aux2);
    	}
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

long pedersenBenchmarkLT(int n, ranGen * rng, G1** ltg, G1** lth){
	G1 *aux1g=g1Generator();
    G1 *aux2g=g1Generator();
    Zp *aux=zpRandom(rng);
    Zp *aux2=zpRandom(rng);
    clock_t start_time,end_time;
	for(int j=0;j<NWARM+NREPEATS;j++){
		zpRandomValue(rng,aux);
		zpRandomValue(rng,aux2);
		if(j==NWARM)
			start_time=clock();
		for(int i=0;i<n;i++){
        	pedersencommitLT(aux1g,aux2g,ltg,lth,aux,aux2);
    	}
	}
	end_time=clock();
	g1Free(aux1g);
	g1Free(aux2g);
    zpFree(aux);
    zpFree(aux2);
    return (long) end_time-start_time;
}

long innerProductBenchmark(int n, ranGen * rng){ //Just assume it is n-exponientiation
    G1 *res1, *res2;
    G1 *auxG1=g1Generator();
    Zp *auxZp=zpFromInt(0);
    G1 **bases;
    Zp **scalars;
    clock_t start_time, end_time;
	bases=malloc(n*sizeof(G1*));
	scalars=malloc(n*sizeof(Zp*));
	for(int i=0;i<n;i++){
		scalars[i]=zpRandom(rng);
		bases[i]=g1Generator();
		zpRandomValue(rng,auxZp);
		g1Mul(bases[i],auxZp);
	}
	for(int j=0;j<NWARM+NREPEATS;j++){
		if(j==NWARM)
			start_time=clock();
		res2=g1Muln(bases,scalars,n);
		g1Free(res2);
	}
	end_time=clock();
	for(int i=0;i<n;i++){
		g1Free(bases[i]);
		zpFree(scalars[i]);
	}
	free(bases);
	free(scalars);
    g1Free(auxG1);
    zpFree(auxZp);
	return end_time-start_time;
}

long credentialBenchmark(int n,ranGen* rng){
	clock_t start_time, end_time;
	int nkeys=2;
	int	nattr=n+5; 
    char * seed="SeedForBenchmarkBinary";
	char * msg="signedMessage";
	int msgLength=13;
	int seedLength=23;
	Zp **attributes=malloc(nattr*sizeof(Zp*));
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
	for(int i=0;i<nattr;i++)
		attributes[i]=zpRandom(rng);
	for(int i=0;i<nkeys;i++)
		keyGen(&(sks[i]),&(pks[i]));
	aggrKey=keyAggr((const publicKey **)pks,nkeys);
	for(int i=0;i<nkeys;i++)
		partialSigns[i]=sign(sks[i],epoch,(const Zp **)attributes);
	combinedSignature=combine((const publicKey **)pks,(const signature **)partialSigns,nkeys);
	for(int j=0;j<NWARM+NREPEATS;j++){
		if(j==NWARM)
			start_time=clock();
		token=presentZkToken(aggrKey,combinedSignature,epoch,(const Zp **)attributes,indexReveal,nIndexReveal,msg,msgLength);
		dpabcZkFree(token);    	
		
	}
	end_time=clock();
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
	return end_time-start_time;
}

long matchingBenchmark(int l,ranGen* rng){
	int totalL=2*l;
	Zp *aux=zpRandom(rng);
	Zp *aux2=zpRandom(rng);
    G1 *g=g1Generator();
	G1 *h=g1Generator();
	G1 *y=g1Generator();
    g1Mul(g,aux);
	zpRandomValue(rng,aux);
	g1Mul(h,aux);
	zpRandomValue(rng,aux);
	g1Mul(y,aux);
	G1 *aux1g=g1Copy(g);
    G1 *aux2h=g1Copy(h);
    clock_t start_time,end_time;
	for(int j=0;j<NWARM+NREPEATS;j++){
		if(j==NWARM)
			start_time=clock();
		for(int i=0;i<totalL;i++){
        	g1Mul(h,aux); //g_i^b_ih_i^r_i (b is a bit, so we only need one actual exponentiation)
    	}
		for(int i=0;i<totalL;i++){
        	g1Mul(h,aux); //h_i^r_i' for "valid branch" of OR proof (the other part is again bit exponentiation so it does not affect)
    	}
		for(int i=0;i<totalL;i++){
        	pedersencommit(aux1g,aux2h,g,h,aux,aux2); //h^r_i''y_i^-c for "simulated branch" of OR proof, where you cannot precompute (nor lookup table) the y_i
    	}
	}
	end_time=clock();
    g1Free(g);
	g1Free(h);
	g1Free(y);
    zpFree(aux);
	zpFree(aux2);
    return (long) end_time-start_time;
}

long matchingBenchmarkLT(int l,ranGen* rng, G1** lth){
	int totalL=2*l;
	G1 *aux1g=g1Generator();
    G1 *aux2g=g1Generator();
	Zp *aux=zpRandom(rng);
	Zp *aux2=zpRandom(rng);
	G1 *y=g1Generator();
	g1Mul(y,aux);
    clock_t start_time,end_time;
	for(int j=0;j<NWARM+NREPEATS;j++){
		zpRandomValue(rng,aux);
		zpRandomValue(rng,aux2);
		if(j==NWARM)
			start_time=clock();
		for(int i=0;i<totalL;i++){
        	g1MulLookup(lth,aux); //g^b_i h^r_i (b is a bit, so we only need one actual exponentiation)
    	}
		for(int i=0;i<totalL;i++){
        	g1MulLookup(lth,aux); //h^r_i' for "valid branch" of OR proof (the other part is again bit exponentiation so it does not affect)
    	}
		for(int i=0;i<totalL;i++){
        	pedersencommitLT1(aux1g,aux2g,lth,y,aux,aux2); //h^r_i''y_i^-c for "simulated branch" of OR proof, where you cannot precompute (nor lookup table) the y_i
    	}
	}
	end_time=clock();
	g1Free(y);
	g1Free(aux1g);
	g1Free(aux2g);
    zpFree(aux);
	zpFree(aux2);
    return (long) end_time-start_time;
}

int main(int argc, char **argv) {
	int useLT=USE_LOOKUP;
	if(argc==2){
		useLT=atoi(argv[1]);
	}
	printf("Start benchmark for useLT value:%d\n",useLT);
    char bytes[]="SeedForbenchmarkingBiometricsPaper";
    ranGen *rng=rgInit(bytes,sizeof(bytes)/sizeof(bytes[0]));
	double resPed,resCred,resInner,resMatch;
    int n=600; //Number of components of the biometric template
	int l=100; //Number of bits used for representation of biometric template components, affects the range proof
	if(useLT){
		int bsize=256;
		Zp *aux=zpRandom(rng);
		G1 *g=g1Generator();
		G1 *h=g1Generator();
		g1Mul(g,aux);
		zpRandomValue(rng,aux);
		g1Mul(h,aux);
		G1** ltg=g1CompLookupTable(g,bsize);
		G1** lth=g1CompLookupTable(h,bsize);
		printf("Bench Pedersen commitments\n");
		resPed= (double) pedersenBenchmarkLT(n,rng,ltg,lth)/ (NREPEATS*CLOCKS_PER_SEC);
		printf("Mean execution time in %f seconds\n",resPed);
		printf("Bench InnerProduct\n");
		resInner=(double) innerProductBenchmark(n,rng)/ (NREPEATS*CLOCKS_PER_SEC);
		printf("Mean execution time in %f seconds\n",resInner);
		printf("Bench Valid Credential\n");
		resCred=(double) credentialBenchmark(n,rng)/ (NREPEATS*CLOCKS_PER_SEC);
		printf("Mean execution time in %f seconds\n",resCred);
		printf("Bench matching proof\n");
		resMatch=(double) matchingBenchmarkLT(l,rng,lth)/ (NREPEATS*CLOCKS_PER_SEC);
		printf("Mean execution time in %f seconds\n",resMatch);
		printf("Total execution time: %f seconds\n",resPed+resCred+resInner+resMatch);
		rgFree(rng);
		g1Free(g);
		g1Free(h);
		zpFree(aux);
		for(int i=0;i<bsize;i++){
			g1Free(ltg[i]);
			g1Free(lth[i]);
		} 
		free(ltg);
		free(lth);
	} else{
		printf("Bench Pedersen commitments\n");
		resPed= (double) pedersenBenchmark(n,rng)/ (NREPEATS*CLOCKS_PER_SEC);
		printf("Mean execution time in %f seconds\n",resPed);
		printf("Bench InnerProduct\n");
		resInner=(double) innerProductBenchmark(n,rng)/ (NREPEATS*CLOCKS_PER_SEC);
		printf("Mean execution time in %f seconds\n",resInner);
		printf("Bench Valid Credential\n");
		resCred=(double) credentialBenchmark(n,rng)/ (NREPEATS*CLOCKS_PER_SEC);
		printf("Mean execution time in %f seconds\n",resCred);
		printf("Bench matching proof\n");
		resMatch=(double) matchingBenchmark(l,rng)/ (NREPEATS*CLOCKS_PER_SEC);
		printf("Mean execution time in %f seconds\n",resMatch);
		printf("Total execution time: %f seconds\n",resPed+resCred+resInner+resMatch);
	}
	
    return 0;
}
