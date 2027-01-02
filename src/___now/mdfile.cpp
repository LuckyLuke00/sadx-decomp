#include "decls.h"
#include "../advertise.h"
#include <string.h>
void FUN_004cb070(void *param_1);

// FUNCTION: SADX 0x0059ce70
extern "C" struct MDHANDLE *MDHeaderOpen(char *fname, int flag)
{
	char local_64j[2][16];
	char *local_44;
	int local_40;
	int local_3ci;
	int local_38;
	SOCFile *local_34;
	unsigned long local_30;
	struct MDHANDLE *local_2cj;
	bool local_25;

	local_34 = new SOCFile();
	local_25 = local_34->Open(fname, 1);
	if (!local_25)
	{
		delete local_34;
		return NULL;
	}
	local_30 = 0;
	if (!local_34->Read(local_64j[0], sizeof(local_64j[0]), &local_30))
	{
		delete local_34;
		return NULL;
	}
	strcpy(local_64j[1], local_64j[0]);
	local_64j[1][11] = '\0';
	if (strcmp(local_64j[1], "archive  V2") != 0)
	{
		delete local_34;
		return NULL;
	}
	if (!local_34->Read(&local_40, sizeof(local_40), &local_30))
	{
		delete local_34;
		return NULL;
	}
	local_2cj = (struct MDHANDLE *)FUN_004cb010(local_40 * sizeof(struct MDHEADER) + sizeof(struct MDHANDLE));
	strcpy(local_2cj->header, local_64j[0]);
	local_2cj->data = NULL;
	local_2cj->mdname = (char *)FUN_004cb010(strlen(fname) + 1);
	strcpy(local_2cj->mdname, fname);
	local_2cj->mdnum = local_40;
	if (!local_34->Read(local_2cj->md, local_40 * sizeof(struct MDHEADER), &local_30))
	{
		delete local_34;
		return NULL;
	}
	if (flag != 0)
	{
		local_2cj->data = FUN_004cb010(local_34->GetSize());
	}
	if (local_2cj->data != NULL)
	{
		local_34->Seek(0, 0);
		if (!local_34->Read(local_2cj->data, local_34->GetSize(), &local_30))
		{
			delete local_34;
			return NULL;
		}
		for (local_38 = 0; local_38 < local_40; local_38++)
		{
			local_2cj->md[local_38].nofs += (unsigned long)local_2cj->data;
			local_2cj->md[local_38].fofs += (unsigned long)local_2cj->data;
		}
	}
	else
	{
		local_44 = (char *)FUN_004cb010(260);
		local_3ci = 0;
		for (local_38 = 0; local_38 < local_40; local_38++)
		{
			local_34->Seek(local_2cj->md[local_38].nofs, 0);
			if (!local_34->Read(local_44, 260, &local_30))
			{
				delete local_34;
				return NULL;
			}
			local_2cj->md[local_38].nofs = (unsigned long)FUN_004cb010(strlen(local_44) + 1);
			strcpy((char *)local_2cj->md[local_38].nofs, local_44);
		}
		FUN_004cb070(local_44);
	}
	delete local_34;
	return local_2cj;
}

// FUNCTION: SADX 0x0059d430
void MDHeaderClose(struct MDHANDLE *mdh)
{
	int local_8g;

	if (mdh == NULL)
	{
		return;
	}
	if (mdh->data != NULL)
	{
		FUN_004cb070(mdh->data);
	}
	else
	{
		for (local_8g = 0; local_8g < mdh->mdnum; local_8g++)
		{
			FUN_004cb070((void *)mdh->md[local_8g].nofs);
		}
	}
	if (mdh != NULL)
	{
		FUN_004cb070(mdh->mdname);
		FUN_004cb070(mdh);
	}
}
