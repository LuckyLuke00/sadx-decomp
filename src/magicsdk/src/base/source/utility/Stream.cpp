#include "decls.h"
#include "../../../../../advertise.h"
#include <stdlib.h>
#include <string.h>

// FUNCTION: SADX 0x0091d7f0
void Magic::Base::Stream::Free()
{
	if (m_Buf != NULL)
	{
		free(m_Buf);
	}
	m_Buf = NULL;
	m_BufReader = NULL;
	m_BufWriter = NULL;
	m_Capacity = 0;
}

// FUNCTION: SADX 0x0091d820
unsigned char *Magic::Base::Stream::GetBuffer() const
{
	return m_Buf;
}

// FUNCTION: SADX 0x0091d830
unsigned long Magic::Base::Stream::Size() const
{
	return m_BufWriter - m_Buf;
}

// FUNCTION: SADX 0x0091d840
Magic::Base::Stream::~Stream()
{
	Free();
}

// FUNCTION: SADX 0x0091d870
bool Magic::Base::Stream::Malloc(unsigned long param_1)
{
	unsigned long var1 = m_BufWriter - m_Buf;
	unsigned long var2 = var1 + param_1;
	if (var2 > m_Capacity)
	{
		if (var1 == 0)
		{
			unsigned long var3 = param_1 <= 512 ? 512 : param_1 * 2;
			m_Buf = (unsigned char *)malloc(var3);
			if (m_Buf != NULL)
			{
				m_BufReader = m_Buf;
				m_BufWriter = m_Buf;
				m_Capacity = var3;
				return true;
			}
			return false;
		}
		else
		{
			unsigned long var3 = var2 * 2;
			m_Buf = (unsigned char *)realloc(m_Buf, var3);
			if (m_Buf == NULL)
			{
				unsigned char *var4 = (unsigned char *)malloc(var3);
				memcpy(var4, m_Buf, var1);
				free(m_Buf);
				m_Buf = var4;
			}
			if (m_Buf != NULL)
			{
				m_BufReader = m_Buf;
				m_BufWriter = m_Buf + var1;
				m_Capacity = var3;
				return true;
			}
			return false;
		}
	}
	return true;
}

// FUNCTION: SADX 0x0091d920
Magic::Base::Stream::Stream(unsigned long param_1)
{
	Malloc(param_1);
}

// FUNCTION: SADX 0x0091d930
bool Magic::Base::Stream::WriteImpl(const void *param_1, unsigned long param_2, unsigned long param_3)
{
	Malloc(param_2);
	memcpy(m_BufWriter, param_1, param_2);
	m_BufWriter += param_2;
	return true;
}

// FUNCTION: SADX 0x0091d960
bool Magic::Base::Stream::WriteByte(const unsigned char *param_1, unsigned long param_2)
{
	if (param_2 == 0)
	{
		return false;
	}
	return WriteImpl(param_1, param_2, 1);
}
