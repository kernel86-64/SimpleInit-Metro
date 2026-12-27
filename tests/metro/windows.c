// SPDX-License-Identifier: LGPL-3.0-or-later
#include <assert.h>
#include <stddef.h>
#include "../../src/gui/metro/windows.h"

int main(void){
	assert(metro_windows_entry("My WINDOWS recovery",NULL));
	assert(metro_windows_entry("wInDoWs", "fs0:/EFI/Boot/bootarm.efi"));
	assert(metro_windows_entry("OS","fs0:\\EFI\\Microsoft\\Boot\\other.efi"));
	assert(metro_windows_entry("OS","file:///eFi/MICROsoft/abc.efi"));
	assert(metro_windows_entry("OS","EFI/Microsoft/tool.efi"));
	assert(metro_windows_entry("OS","BOOTMGFW.EFI"));
	assert(metro_windows_entry("OS","/custom/Bootmgfw.efi"));
	assert(!metro_windows_entry("Window",NULL));
	assert(!metro_windows_entry("OS","/EFI/MicrosoftBackup/tool.efi"));
	assert(!metro_windows_entry("OS","/otherEFI/Microsoft/tool.efi"));
	assert(!metro_windows_entry("OS","/EFI/Boot/bootmgfw.efi.bak"));
	assert(!metro_windows_entry("OS","/EFI/Boot/mybootmgfw.efi"));
	assert(!metro_windows_entry("OS","/EFI/Boot/bootarm.efi"));
	assert(!metro_windows_entry("",NULL));
}
