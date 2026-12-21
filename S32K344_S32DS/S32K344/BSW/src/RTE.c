/*
 * RTE.c
 *
 *  Created on: 2026年11月2日
 *      Author: CENSORED
 */


#include "rtwtypes.h"
#include "Dio.h"
#include "Dio_Cfg.h"
#include "DSC.h"
#include <stddef.h>

uint8_T BSW_stKL15 = 0;

/*
 * 0x2F force-control registers.  They are owned and written by the UDS DCM
 * (UDS_DcmForceCtrl[] in UDS_DcmCfg.c): 0xFF = released (the output follows
 * the ASW signal), 0/1 = forced output level.  The RTE only applies the
 * register value to the pin in RTE_OUT_POLL().
 */
extern unsigned char UDS_DcmForceCtrl[];

typedef struct
{
	const Dio_ChannelType DioChannel;
	uint8_T * const Res;
}GPIO_IN_STU;

typedef struct
{
	const Dio_ChannelType DioChannel;
	const uint8_T * const Res;
	const uint8_T * const ForceCtrl;
	uint8_T Delay;
}GPIO_OUT_STU;

static GPIO_IN_STU GPIO_IN_RTE[] =
{
		{DioConf_DioChannel_DioChannel_PC20, &BSW_stKL15},
};

static GPIO_OUT_STU GPIO_OUT_RTE[] =
{
		{DioConf_DioChannel_DioChannel_PA29, &ASW_stLEDR1Ctrl, &UDS_DcmForceCtrl[0], 0xFF},
		{DioConf_DioChannel_DioChannel_PA30, &ASW_stLEDG1Ctrl, &UDS_DcmForceCtrl[1], 0xFF},
		{DioConf_DioChannel_DioChannel_PA31, &ASW_stLEDB1Ctrl, &UDS_DcmForceCtrl[2], 0xFF},
		{DioConf_DioChannel_DioChannel_PB18, &ASW_stLEDY1Ctrl, &UDS_DcmForceCtrl[3], 0xFF},
};

static void RTE_IN_POLL(void)
{
	for(unsigned int i = 0; i < (sizeof(GPIO_IN_RTE)/sizeof(GPIO_IN_STU)); i++)
	{
		*GPIO_IN_RTE[i].Res = Dio_ReadChannel(GPIO_IN_RTE[i].DioChannel);
	}
}

static void RTE_OUT_POLL(void)
{
	for(unsigned int i = 0; i < (sizeof(GPIO_OUT_RTE)/sizeof(GPIO_OUT_STU)); i++)
	{
		if(GPIO_OUT_RTE[i].ForceCtrl != NULL && *GPIO_OUT_RTE[i].ForceCtrl != 0xFF)
		{
			if(*GPIO_OUT_RTE[i].ForceCtrl == GPIO_OUT_RTE[i].Delay) continue;
			Dio_WriteChannel(GPIO_OUT_RTE[i].DioChannel,(Dio_LevelType)(*GPIO_OUT_RTE[i].ForceCtrl));
			GPIO_OUT_RTE[i].Delay = *GPIO_OUT_RTE[i].ForceCtrl;

		}
		else
		{
			if(*GPIO_OUT_RTE[i].Res == GPIO_OUT_RTE[i].Delay) continue;
			Dio_WriteChannel(GPIO_OUT_RTE[i].DioChannel,(Dio_LevelType)(*GPIO_OUT_RTE[i].Res));
			GPIO_OUT_RTE[i].Delay = *GPIO_OUT_RTE[i].Res;
		}
	}
}

void RTE_POLLING(void)
{
	RTE_IN_POLL();
	RTE_OUT_POLL();
}
