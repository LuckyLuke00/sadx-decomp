#include "decls.h"
#include <stdio.h>
#include <windows.h>
#include "../../../../../../advertise.h"

// FUNCTION: SADX 0x009280e0
unsigned long Magic::Base::FileImpl::GetSize() const
{
	if (m_pFile == NULL)
	{
		return -1;
	}
	long var1 = ftell(m_pFile);
	fseek(m_pFile, 0, SEEK_END);
	long var2 = ftell(m_pFile);
	fseek(m_pFile, var1, SEEK_SET);
	return var2;
}

// FUNCTION: SADX 0x00928120
bool Magic::Base::FileImpl::GetEof() const
{
	if (m_pFile == NULL)
	{
		return true;
	}
	return feof(m_pFile) != 0;
}

// FUNCTION: SADX 0x00928140
bool Magic::Base::FileImpl::Seek(long param_1, int param_2)
{
	if (m_pFile == NULL)
	{
		return false;
	}
	int var1 = SEEK_SET;
	switch (param_2)
	{
	case File::FSEEK_SET:
		var1 = SEEK_SET;
		break;
	case File::FSEEK_CUR:
		var1 = SEEK_CUR;
		break;
	case File::FSEEK_END:
		var1 = SEEK_END;
		break;
	}
	return fseek(m_pFile, param_1, var1) == 0;
}

// FUNCTION: SADX 0x00928190
bool Magic::Base::FileImpl::Write(const void *param_1, unsigned long param_2, unsigned long *param_3)
{
	if (m_pFile == NULL)
	{
		return false;
	}
	unsigned long var1 = fwrite(param_1, 1, param_2, m_pFile);
	if (param_3 != NULL)
	{
		*param_3 = var1;
	}
	return true;
}

// FUNCTION: SADX 0x009281c0
bool Magic::Base::FileImpl::Read(void *param_1, unsigned long param_2, unsigned long *param_3)
{
	if (m_pFile == NULL)
	{
		return false;
	}
	unsigned long var1 = fread(param_1, 1, param_2, m_pFile);
	if (param_3 != NULL)
	{
		*param_3 = var1;
	}
	return true;
}

// FUNCTION: SADX 0x009281f0
bool Magic::Base::FileImpl::Close()
{
	if (m_pFile == NULL)
	{
		return false;
	}
	fclose(m_pFile);
	m_pFile = NULL;
	return true;
}

// FUNCTION: SADX 0x00928210
Magic::Base::FileImpl::~FileImpl()
{
	Close();
}

// FUNCTION: SADX 0x00928230
Magic::Base::FileImpl::FileImpl()
{
	m_pFile = NULL;
}

// FUNCTION: SADX 0x00928240
bool Magic::Base::FileImpl::Remove(const std::string& param_1)
{
	return DeleteFileA(param_1.c_str()) != 0;
}

// FUNCTION: SADX 0x00928260
bool Magic::Base::FileImpl::Open(const std::string& param_1, int param_2)
{
	Close();
	std::string var1;
	switch (param_2)
	{
	case File::FO_CREATE:
		var1 = "wb+";
		break;
	case File::FO_READ:
		var1 = "rb";
		break;
	case File::FO_WRITE:
		var1 = "wb";
		break;
	case File::FO_APPEND:
		var1 = "ab+";
		break;
	case File::FO_READ_WRITE:
		var1 = "rb+";
		break;
	}
	m_pFile = fopen(param_1.c_str(), var1.c_str());
	return m_pFile != NULL;
}
