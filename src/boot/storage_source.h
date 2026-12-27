// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include <Uefi.h>
#include <Protocol/DevicePath.h>
#include <string.h>

// The controller precedes any partition and file nodes. Do not infer the
// medium from a filesystem alias, partition number or removable-media flag.
static inline char *boot_storage_source(const EFI_DEVICE_PATH_PROTOCOL *dp){
	// Exynos441xPkg/Drivers/SdCardDxe publishes a vendor node for each slot.
	static const EFI_GUID emmc={0x6b5f2cf0,0x8a3d,0x4c1e,{0x9a,0x11,0x22,0x33,0x44,0x55,0x66,0x01}};
	static const EFI_GUID sd={0x6b5f2cf0,0x8a3d,0x4c1e,{0x9a,0x11,0x22,0x33,0x44,0x55,0x66,0x02}};
	while(dp&&dp->Type!=END_DEVICE_PATH_TYPE){
		UINTN len=dp->Length[0]|(dp->Length[1]<<8);
		if(len<sizeof(*dp))break;
		if(dp->Type==HARDWARE_DEVICE_PATH&&dp->SubType==HW_VENDOR_DP&&len>=sizeof(VENDOR_DEVICE_PATH)){
			const void *guid=(const UINT8*)dp+sizeof(*dp);
			if(!memcmp(guid,&emmc,sizeof(emmc)))return "eMMC";
			if(!memcmp(guid,&sd,sizeof(sd)))return "microSD";
		}
		if(dp->Type==MESSAGING_DEVICE_PATH){
			if(dp->SubType==MSG_EMMC_DP&&len>=sizeof(EMMC_DEVICE_PATH))return "eMMC";
			if(dp->SubType==MSG_SD_DP&&len>=sizeof(SD_DEVICE_PATH))return "microSD";
		}
		dp=(const EFI_DEVICE_PATH_PROTOCOL*)((const UINT8*)dp+len);
	}
	return NULL;
}
