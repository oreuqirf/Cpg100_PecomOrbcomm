/*
 * gps.c
 *
 *  Created on: 27 de oct. de 2022
 *      Author: friq
 */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"
#include "hw_pinmap.h"

#include <stdio.h>
#include <stdlib.h>


/* Private typedef -----------------------------------------------------------*/

typedef struct {
	int32_t dd;
	int32_t degrees;
	float   minutes;
	char    hemisphere;
}wgs84_t;


/* Private variables ----------------------------------------------------------*/


/* Private function prototypes -----------------------------------------------*/


/* Private Function ----------------------------------------------------------*/

/*
 * Convert GPS from WGS84 Format (degreesMinutes) To Decimal
 *
 */
void
gps_ConvertToDecimal(wgs84_t * tude)
{
  float tmpf;
int32_t tmpi;

	tmpf  = tude->minutes / 60;
	tmpf *= 100000;
	tude->dd = (int32_t)tmpf;
	tmpi  = tude->degrees;
	tmpi *= 100000;
	tude->dd += tmpi;

    if(tude->hemisphere == 'S'){
      	tude->dd *= (-1.0);
       	}

    if(tude->hemisphere == 'W'){
      	tude->dd *= (-1.0);
       	}

}

