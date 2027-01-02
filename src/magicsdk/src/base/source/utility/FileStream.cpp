#include "decls.h"
#include "../../../../../advertise.h"

// FUNCTION: SADX 0x0091d9a0
unsigned long Magic::Base::FileStream::GetSize() const
{
	if (m_pFileStream != NULL)
	{
		return m_pFileStream->Size();
	}
	return 0;
}

// FUNCTION: SADX 0x0091d9b0
void *Magic::Base::FileStream::GetBuffer() const
{
	if (m_pFileStream != NULL)
	{
		return m_pFileStream->GetBuffer();
	}
	return NULL;
}

// FUNCTION: SADX 0x0091d9c0
void Magic::Base::FileStream::ReleaseStream()
{
	if (m_pFileStream != NULL)
	{
		delete m_pFileStream;
	}
	m_pFileStream = NULL;
}

// FUNCTION: SADX 0x0091da10
Magic::Base::FileStream::~FileStream()
{
	ReleaseStream();
}

// FUNCTION: SADX 0x0091da60
Magic::Base::FileStream::FileStream()
{
	m_pFileStream = NULL;
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x0091da70
bool Magic::Base::FileStream::ReadFile(const std::string& param_1)
{
	if (param_1.empty())
	{
		return false;
	}
	if (m_pFileStream != NULL)
	{
		ReleaseStream();
	}
	m_pFileStream = new Stream;
	File var1;
	if (var1.Open(param_1, File::FO_READ))
	{
		unsigned char var2[256];
		unsigned long var3;
		do
		{
			var3 = 0;
			if (!var1.Read(var2, sizeof(var2), &var3))
			{
				break;
			}
			if (var3 != 0)
			{
				m_pFileStream->WriteByte(var2, var3);
			}
		}
		while (var3 >= sizeof(var2));
		return true;
	}
	return false;
}
