#ifndef DPABC_H
#define DPABC_H

#include <Zp.h>
#include <g1.h>
#include <g2.h>
#include <g3.h>
#include <pair.h>

typedef struct secretKeyImpl secretKey;
typedef struct publicKeyImpl publicKey;
typedef struct signatureImpl signature;
typedef struct zkTokenImpl zkToken;

/**
 * @brief Generate secret and public key pair. They must be freed after use
 * 
 * @param sk Pointer to a pointer to secret key, so it can be modified (i.e., after method *sk will point to the secret key)
 * @param pk Pointer to a pointer to public key, so it can be modified (i.e., after method *pk will point to the pulic key)
 */
void keyGen(secretKey ** sk, publicKey ** pk);




#endif 