#include "posInterface.h"
#include "crossCutting.h"
#include "business_common.h"

//#define EXP_DAY 25

// define app_entry for coremanage to call
void appMain(void);
typedef void (*core_app_start)(void);
const core_app_start app_entry __attribute__((at(APP_CORE_START + MCU_BASE_ADDR))) = appMain;
// end

const char ver[20] __attribute__((at(APP_START + MCU_BASE_ADDR))) = APP_VER;

// RTOS entry point
void appMain(void)
{
	int result = 0;

	initRam();
	sdkSysInit();
	// scrSetScreenLight(3);
	lvgl_init();

#if defined DEBUG_MODE
	sdkLogSetLevel(4);
#else
	sdkLogSetLevel(0);
#endif

	TraceTxt("App Start ...");

	result = moduleInit();
	TraceTxt(">>>>>>>>>>>>>> moduleInit [%d] <<<<<<<<<<<<<<<<", result);
    CheckDeviceUpgrade(false);
	while (1)
	{
		//int dt[6] = {0};

		//dtGetSystemDateTime(dt);
		//TraceTxt("=============================================================");
		//TraceTxt("======>Date is: %d, %d, %d, %d", dt[0], dt[1], dt[2], dt[3]);
		//TraceTxt("=============================================================");
		//if (EXP_DAY > dt[2])
		//{
			result = splashMenu();
			TraceTxt("@@ mainapp::splashMenu [%d] @@", result);

			if (result == ActionReset)
			{
				break;
			}
			else
			{
				splashMenuAction(result);
			}

			// while(1)
		//}
		//else
		//{
		//	pubPowerOff();
		//}
	}

	if (setting.connectionType == SOCKET_ROUTE_CELLULAR)
		sdkCellularClose();
	else
		sdkWifiClose();

	pubRestart();
}
