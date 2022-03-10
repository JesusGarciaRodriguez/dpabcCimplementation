/**
 * @file Dpabc_types.h
 * @author Jesús García Rodríguez
 * @brief Type definitions (encapsulations) for dp-ABC elements and freeing methods
 *
 * This file defines the encapsulated types that will represent the elements srelated to a dp-ABC: keys, 
 * signatures, zero-knowledge tokens...
 * 
 * @see https://github.com/JesusGarciaRodriguez/dpabcCimplementation
 */
#ifndef DPABC_TYPES_H
#define DPABC_TYPES_H

#include <Zp.h>
#include <g1.h>
#include <g2.h>
#include <g3.h>

/**
 * @brief Encapsulated definition of the representation of a secret key of the scheme
 * 
 */
typedef struct secretKeyImpl secretKey;

/**
 * @brief Encapsulated definition of the representation of a public key of the scheme
 * 
 */
typedef struct publicKeyImpl publicKey;

/**
 * @brief Encapsulated definition of the representation of a signature of the scheme
 * 
 */
typedef struct signatureImpl signature;

/**
 * @brief Encapsulated definition of the representation of a zero knowledge presentation token of the scheme
 * 
 */
typedef struct zkTokenImpl zkToken;

/**
 * @brief Free memory from publicKey (and all its elements)
 * 
 * @param pk 
 */
void dpabcPkFree(publicKey *pk);

/**
 * @brief Free memory from secret key (and all its elements)
 * 
 * @param sk 
 */
void dpabcSkFree(secretKey *sk);

/**
 * @brief Free memory from signature (and all its elements)
 * 
 * @param sign 
 */
void dpabcSignFree(signature *sign);

/**
 * @brief Free memory from secret zk token (and all its elements)
 * 
 * @param zk 
 */
void dpabcZkFree(zkToken *zk);


#endif 