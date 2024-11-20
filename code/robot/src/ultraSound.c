#include <wiringPi.h>
#include <stdio.h>
#include <sys/time.h>
#include "ultraSound.h"

void ULTRASOUND_init(void)
{
	pinMode(ULTRA_ECHO, INPUT);
	pinMode(ULTRA_TRIG, OUTPUT);
}

float ULTRASOUND_disMeasure(void)
{
	struct timeval tv1;
	struct timeval tv2;
	long start, stop;
	float dis;

	digitalWrite(ULTRA_TRIG, LOW);
	delayMicroseconds(2);

	digitalWrite(ULTRA_TRIG, HIGH);  //produce a pluse
	delayMicroseconds(10);
	digitalWrite(ULTRA_TRIG, LOW);

	while(!(digitalRead(ULTRA_ECHO) == 1));
	gettimeofday(&tv1, NULL);           //current time

	while(!(digitalRead(ULTRA_ECHO) == 0));
	gettimeofday(&tv2, NULL);           //current time

	start = tv1.tv_sec * 1000000 + tv1.tv_usec;
	stop  = tv2.tv_sec * 1000000 + tv2.tv_usec;

	dis = (float)(stop - start) / 1000000 * 34000 / 2;  //count the distance

	return dis;
}
