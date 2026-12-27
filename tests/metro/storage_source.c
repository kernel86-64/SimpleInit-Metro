// SPDX-License-Identifier: LGPL-3.0-or-later
#include <assert.h>
#include "../../src/boot/storage_source.h"

int main(void){
	struct {
		VENDOR_DEVICE_PATH slot;
		HARDDRIVE_DEVICE_PATH partition;
		EFI_DEVICE_PATH_PROTOCOL end;
	} disk={
		.slot={{HARDWARE_DEVICE_PATH,HW_VENDOR_DP,{sizeof(VENDOR_DEVICE_PATH),0}},
		       {0x6b5f2cf0,0x8a3d,0x4c1e,{0x9a,0x11,0x22,0x33,0x44,0x55,0x66,1}}},
		.partition={.Header={MEDIA_DEVICE_PATH,MEDIA_HARDDRIVE_DP,{sizeof(HARDDRIVE_DEVICE_PATH),0}},.PartitionNumber=1},
		.end={END_DEVICE_PATH_TYPE,END_ENTIRE_DEVICE_PATH_SUBTYPE,{4,0}}
	};
	EFI_DEVICE_PATH_PROTOCOL *dp=&disk.slot.Header;
	assert(!strcmp(boot_storage_source(dp),"eMMC"));
	disk.slot.Guid.Data4[7]=2;
	assert(!strcmp(boot_storage_source(dp),"microSD"));
	disk.partition.PartitionNumber=4;
	assert(!strcmp(boot_storage_source(dp),"microSD"));
	disk.slot.Guid.Data1++;
	assert(!boot_storage_source(dp));
	assert(!boot_storage_source(&disk.partition.Header));
	assert(!boot_storage_source(NULL));
	dp->Length[0]=0;
	assert(!boot_storage_source(dp));
	SD_DEVICE_PATH sd={{MESSAGING_DEVICE_PATH,MSG_SD_DP,{sizeof(SD_DEVICE_PATH),0}},0};
	EMMC_DEVICE_PATH emmc={{MESSAGING_DEVICE_PATH,MSG_EMMC_DP,{sizeof(EMMC_DEVICE_PATH),0}},0};
	assert(!strcmp(boot_storage_source(&sd.Header),"microSD"));
	assert(!strcmp(boot_storage_source(&emmc.Header),"eMMC"));
}
