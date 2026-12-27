// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include <stdbool.h>
#include <strings.h>

// Accept both filesystem URLs and native EFI paths. Match whole directory
// components so that e.g. EFI/MicrosoftBackup does not qualify.
static inline bool metro_windows_entry(const char *title,const char *path){
	for(const char *p=title;p&&*p;p++)
		if(!strncasecmp("windows",p,7))return true;
	if(!path)return false;
	const char *file=path;
	bool efi=false;
	for(const char *p=path;*p;p++){
		if(*p!='/'&&*p!='\\')continue;
		if(p==file){file=p+1;continue;}
		if(efi&&p-file==9&&!strncasecmp("microsoft",file,9)&&p[1])return true;
		efi=p-file==3&&!strncasecmp("efi",file,3);
		file=p+1;
	}
	return !strcasecmp(file,"bootmgfw.efi");
}
