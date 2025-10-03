/*
 * gps.h
 *
 *  Created on: 20 de set. de 2021
 *      Author: friq
 */

#ifndef GPS_H_
#define GPS_H_


typedef struct {
	int32_t dd;
    int32_t degrees;
    float   minutes;
    char    hemisphere;
}wgs84_t;


wgs84_t * gps_GetLatitude(void);
wgs84_t * gps_GetLongitude(void);

void gps_ConvertToDecimal(wgs84_t * tude);



#endif /* GPS_H_ */
