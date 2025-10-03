/*
 * timestamp.h
 *
 *  Created on: 17 de nov. de 2021
 *      Author: friq
 */


#ifndef TIMESTAMP_H_
#define TIMESTAMP_H_



typedef struct TimeStamp_t{
    int32_t DoW;
    int32_t YY;
    int32_t MM;
    int32_t DD;
    int32_t hh;
    int32_t mm;
    int32_t ss;
}timestamp_t;



#endif /* TIMESTAMP_H_ */
