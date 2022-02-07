#ifndef DPABC_H
#define DPABC_H

#ifndef NATTRINI
#define NATTRINI 4
#endif 

#include <Zp.h>
#include <g1.h>
#include <g2.h>
#include <g3.h>
#include <pair.h>
#include <Dpabc_types.h>


/**
 * @brief Change the number of attributes considered for the operations of the scheme
 * 
 * @param n Number of attributes
 */
void changeNattr(int n);


/**
 * @brief Seed the secure random number generator used in the scheme
 * 
 * @param seed Seed
 * @param n Seed length
 */
void seedRng(char* seed, int n);

/**
 * @brief Generate secret and public key pair. They must be freed after use
 * 
 * @param sk Pointer to a pointer to secret key, so it can be modified (i.e., after method *sk will point to the secret key)
 * @param pk Pointer to a pointer to public key, so it can be modified (i.e., after method *pk will point to the pulic key)
 */
void keyGen(secretKey ** sk, publicKey ** pk);


/**
 * @brief Frees all necessary data associated to the scheme, e.g., rng
 * 
 */
void freeStateData();


#endif 