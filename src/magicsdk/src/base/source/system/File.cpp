#include "decls.h"
#include "../../../../../advertise.h"

// FUNCTION: SADX 0x009285c0
unsigned long Magic::Base::File::GetSize() const
{
	return m_pFile->GetSize();
}

// FUNCTION: SADX 0x00928610
bool Magic::Base::File::GetEof() const
{
	return m_pFile->GetEof();
}

// FUNCTION: SADX 0x00928630
bool Magic::Base::File::Seek(long param_1, int param_2)
{
	return m_pFile->Seek(param_1, param_2);
}

// FUNCTION: SADX 0x00928680
bool Magic::Base::File::Write(const void *param_1, unsigned long param_2, unsigned long *param_3)
{
	return m_pFile->Write(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x009286c0
bool Magic::Base::File::Read(void *param_1, unsigned long param_2, unsigned long *param_3)
{
	return m_pFile->Read(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x00928700
bool Magic::Base::File::Close()
{
	return m_pFile->Close();
}

// FUNCTION: SADX 0x00928720
bool Magic::Base::File::Remove(const std::string& param_1)
{
	return FileImpl::Remove(param_1);
}

// FUNCTION: SADX 0x00928740
Magic::Base::File::~File()
{
	delete m_pFile;
}

// FUNCTION: SADX 0x00928790
Magic::Base::File::File()
{
	m_pFile = new FileImpl;
}

// FUNCTION: SADX 0x00928810
bool Magic::Base::File::Open(const std::string& param_1, int param_2)
{
	m_FileName = param_1;
	return m_pFile->Open(param_1, param_2);
}
