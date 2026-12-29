#pragma once

#include <math.h>
#include <stdio.h>
#include <string>
#pragma push_macro("_HAS_TR1")
#pragma push_macro("_HAS_TR1_IMPORTS")
#pragma push_macro("_HAS_CPP0X")
#undef _HAS_TR1
#undef _HAS_TR1_IMPORTS
#undef _HAS_CPP0X
#define _HAS_TR1 0
#define _HAS_TR1_IMPORTS 0
#define _HAS_CPP0X 0
#include <vector>
#include <list>
#include <map>
#pragma pop_macro("_HAS_TR1")
#pragma pop_macro("_HAS_TR1_IMPORTS")
#pragma pop_macro("_HAS_CPP0X")

extern const float DAT_0098fa14;
extern const float DAT_0098fc50;

// VTABLE: SADX 0x00956bb4
class SOCController
{
public:
	enum ControllerButton { AXIS_LX = 11, AXIS_LY = 12 };
	virtual ~SOCController() {}
	virtual void FUN_004321e0();
	virtual bool FUN_00431c60(ControllerButton) const;
	virtual bool FUN_00431d10(ControllerButton) const;
	virtual float FUN_00431e50(ControllerButton) const;
	virtual bool FUN_00432010(int, int);
	virtual bool FUN_00431e90();
	virtual bool FUN_00432100(int, int, double);
	virtual bool FUN_00431ee0();
	virtual void* FUN_00431f00(void*);
	virtual void* FUN_00431fa0(void*);
private:
	char field_0x4[0x24];
};

// VTABLE: SADX 0x00956be4
class SOCControllerAll : public SOCController
{
public:
	virtual void FUN_004321e0() {}
	virtual bool FUN_00431c60(ControllerButton) const;
	virtual bool FUN_00431d10(ControllerButton) const;
	virtual float FUN_00431e50(ControllerButton) const { return 0.0f; }
	virtual bool FUN_00432010(int, int) { return false; }
	virtual bool FUN_00431e90() { return false; }
	virtual bool FUN_00432100(int, int, double) { return false; }
	virtual bool FUN_00431ee0() { return false; }
};

namespace Magic
{
namespace Base
{
template<class T> class Singleton;
}
}

class SOCInput
{
public:
	int FUN_00424910(int param_1);
	void FUN_00424950(int param_1);
	int FUN_00424960();
	int FUN_00424a70();
	int FUN_00424a80();
	void FUN_00424a90(int param_1, int param_2);
	void FUN_00424ac0();
	SOCController* FUN_00424b40();
private:
	friend class Magic::Base::Singleton<SOCInput>;
	SOCInput();
	int m_ActiveIndex;
	SOCController* m_pController[8];
	char field_0x24[0x24];
	int field_0x48;
};

struct FUN_0040b860_0
{
	virtual ~FUN_0040b860_0();
	virtual void FUN_00923cc0() = 0;
	virtual void FUN_00923a10() = 0;
	virtual void FUN_00923bd0() = 0;
	virtual bool FUN_00924190(const std::string& param_1, int param_2, int param_3) = 0;
	virtual void FUN_00923af0(int param_1, int param_2, int param_3) = 0;
	virtual void FUN_009240d0() = 0;
	virtual bool FUN_00923f30(int param_1) = 0;
	virtual void FUN_00923ab0() = 0;
	virtual void FUN_00923a80() = 0;
	virtual void FUN_00923a60() = 0;
	virtual void FUN_009239a0() = 0;
	virtual void FUN_00923910() = 0;
	virtual float FUN_00923900() = 0;
	virtual void FUN_00924020(float param_1) = 0;
	virtual void FUN_009238b0(float param_1) = 0;
	virtual float FUN_009238a0() = 0;
	virtual void FUN_00923eb0(float param_1) = 0;
	virtual bool FUN_00923d00(float param_1, float param_2, float param_3) = 0;
	virtual bool FUN_00923880(float param_1) = 0;
	virtual bool FUN_00923860(float param_1) = 0;
	virtual void FUN_00923840(float param_1) = 0;
	virtual int FUN_009237c0() = 0;
	virtual void FUN_0040b8a0() = 0;
};

struct FUN_0040b100_0
{
	virtual void FUN_0092c4c0(int param_1, int param_2) = 0;
	virtual void FUN_0092c6b0() = 0;
	virtual void FUN_0092c530() = 0;
	virtual void FUN_0092c7f0(int param_1, int param_2) = 0;
	virtual FUN_0040b860_0* FUN_0092c910() = 0;
	virtual FUN_0040b860_0* FUN_0092c6d0(void* param_1, int param_2, int* param_3) = 0;
	virtual int FUN_0092c480(FUN_0040b860_0* param_1) = 0;
	virtual ~FUN_0040b100_0();
};

struct FUN_004261d0_0
{
	void FUN_009247c0(FUN_0040b100_0* param_1);
	FUN_0040b100_0* FUN_009247e0(int* param_1, int param_2);
};

class SOCAudioSystem
{
public:
	bool FUN_00425ac0();
	bool FUN_00425ad0(int param_1);
	void FUN_00425b00(int param_1);
	void FUN_00425b50();
	void FUN_00425ba0();
	void FUN_00425bd0(int param_1, int param_2);
	bool FUN_00425c10(int param_1, float param_2, float param_3, float param_4);
	bool FUN_00425c50(int param_1, float param_2, float param_3);
	void FUN_00425cb0(int param_1, float param_2);
	void FUN_00425db0();
	void FUN_00425e30();
	void FUN_00425ec0();
	bool FUN_00425f20(int param_1, void *param_2, int param_3, int param_4);
	bool FUN_00426020(int param_1, void *param_2, int param_3, int param_4);
	void FUN_00426130(int param_1, int param_2);
private:
	friend class Magic::Base::Singleton<SOCAudioSystem>;
	friend class SOCAudio;
	SOCAudioSystem();
	~SOCAudioSystem();
	bool field_0x0;
	FUN_0040b860_0* field_0x4[36];
	void* field_0x94[36];
	int field_0x124[36];
	FUN_0040b100_0* field_0x1b4;
};

struct LBOnData
{
	wchar_t strRank[16];
	wchar_t strGameRtag[16];
	wchar_t strData[16];
	wchar_t strScore[16];
};

namespace Magic
{
namespace Base
{
class FileImpl
{
public:
	FILE* m_pFile;
};
class File
{
public:
	File();
	~File();
	long FUN_009285c0();
	bool Open(const std::string& param_1, int param_2);
	void FUN_00435420();
	bool FUN_00928630(int param_1, int param_2);
	bool FUN_009286c0(void* param_1, size_t param_2, unsigned long* param_3);
private:
	FileImpl* m_pFile;
	std::string m_FileName;
};
class IniFile
{
public:
	IniFile();
	~IniFile();
	int FUN_0092b1b0(const std::string&, const std::string&, const std::string&);
	int FUN_0092b2b0(const std::string&);
private:
	File* Fini;
	std::map<std::string, std::string> FileMap;
	std::string Filename;
	bool blOpenSuccess;
	bool blChanged;
};

template<class T> class Singleton
{
public:
	~Singleton()
	{
		if (m_pSubject != 0)
		{
			delete m_pSubject;
			m_pSubject = 0;
		}
	}
	T* GetSubject()
	{
		if (m_pSubject == 0)
			m_pSubject = new T;
		return m_pSubject;
	}
	T* operator->()
	{
		return GetSubject();
	}
	static Singleton s_Instance;
private:
	T* m_pSubject;
};
template<class T> Singleton<T> Singleton<T>::s_Instance;

// PLACEHOLDER: UNKNOWN_SINGLETON_SUBJECT_MACRO: the bytes read the subject of this singleton instance; the source form of that access is unknown.
#define UNKNOWN_SINGLETON_SUBJECT_MACRO(param_1) (param_1).GetSubject()

class TimerImpl;
class Timer
{
public:
	Timer();
	double FUN_00929760();
private:
	TimerImpl* m_pTimer;
};
class App
{
public:
	static int Get(const char* param_1);
};
}

namespace MATH
{
class Math
{
public:
	template<class T> static T AngleUniform(T param_1)
	{
		param_1 = (T)fmod(param_1, DAT_0098fc50);
		return param_1 >= 0.0 ? param_1 : param_1 + DAT_0098fc50;
	}
};
}

namespace RenderCore
{
class Resource
{
public:
	Resource() : m_ResType(11), m_ResPool(1), m_pUserData(0), m_ResMask(0) {}
	virtual ~Resource();
protected:
	int m_ResType;
	int m_ResPool;
	void* m_pUserData;
	unsigned int m_ResMask;
	std::string m_Name;
	std::string m_Path;
};

// VTABLE: SADX 0x00a5ce08
class Texture : public Resource
{
public:
	Texture();
	virtual ~Texture();
	bool Load(void*, int, int, int, int, int);
	void Unlock();
	bool Lock(int, class LockedSurface*, struct GRect_t*, int);
	void FUN_00922750();
	int FUN_009227f0();
	int FUN_00922850();
	int FUN_00922870();
private:
	int m_TexType;
	int m_TexSize;
	int m_TexFlags;
	int m_Width;
	int m_Height;
	int m_Depth;
	int m_Format;
	int m_Usage;
	int m_MipmapLevelCount;
	bool m_IsLocked;
};

class LockedSurface
{
public:
	LockedSurface();
	~LockedSurface();
	Texture* FUN_009225a0();
	int FUN_009225b0();
	int field_0x0;
	int field_0x4;
	Texture* field_0x8;
	int field_0xc;
};

namespace DeviceUtility
{
int GetSizeByPixelFormatInBit(int);
}
}
}

struct FUN_00412290_1
{
	char* field_0x0;
	char field_0x4[0x14];
};

struct FUN_00412290_0
{
	int FUN_00412290(struct _GUID param_1);
	int field_0x0;
	int field_0x4;
	char field_0x8[8];
	char* field_0x10;
	char field_0x14[4];
	char* field_0x18;
	char field_0x1c[4];
	std::vector<FUN_00412290_1> field_0x20;
};

class SOCFile : public Magic::Base::File
{
public:
	bool Open(const std::string& param_1, int param_2);
	static std::string ToLower(const std::string& param_1);
};

class SOCAudio
{
public:
	SOCAudio();
	void Stop();
	void FUN_00425a60();
	void FUN_00425a70();
	void FUN_00425a80(float param_1);
	int FUN_00425aa0();
	~SOCAudio();
	bool Open(const std::string& param_1);
	void Play(float param_1, int param_2);
private:
	FUN_0040b860_0* field_0x0;
};

class SOCIniFile : public Magic::Base::IniFile
{
public:
	SOCIniFile() {}
	~SOCIniFile() {}
	int FUN_0067edf0(const std::string&);
};

class SOCFileStream
{
public:
	SOCFileStream();
	~SOCFileStream();
	bool ReadFile(const std::string&);
	char* FUN_00424960();
	unsigned int FUN_0040b8a0();
private:
	void* field_0x0;
	int field_0x4;
};

struct FUN_00402dc0_0
{
	virtual ~FUN_00402dc0_0();
};

class SOCSystem
{
public:
	SOCSystem();
	bool FUN_00403820(FUN_00402dc0_0*);
	void* FUN_004035e0(const std::string&);
	void* GetFuncAddress(void*, char*);
};

class SOCTimer : public Magic::Base::Timer
{
public:
	int FUN_004caf80();
};

class SOCRender
{
public:
	void SetSpecularEnable(bool param_1);
	void UIShaderSet();
	void FUN_00419d00(int param_1);
	void FUN_0041b120(int param_1, int param_2);
	void FUN_00419cf0(int param_1);
	void FUN_004207c0();
private:
	char field_0x0[0x2798];
	int field_0x2798;
	int field_0x279c;
};

// GLOBAL: SADX 0x0629c340
// Magic::Base::Singleton<SOCAudioSystem>::s_Instance

// GLOBAL: SADX 0x0629c344
// Magic::Base::Singleton<SOCInput>::s_Instance

// GLOBAL: SADX 0x00a5b648
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::npos

extern Magic::Base::Singleton<SOCSystem> DAT_0629c338;
extern Magic::Base::Singleton<SOCTimer> DAT_05ab4304;

// FUNCTION: SADX 0x00405f00
inline class SOCInput* FUN_00405f00()
{
	return UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCInput>::s_Instance);
}

// FUNCTION: SADX 0x0041a800
inline class SOCTimer* FUN_0041a800()
{
	return UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_05ab4304);
}

struct FUN_0040e170_0
{
	std::string field_0x0;
	int field_0x1c;
	int field_0x20;
	FUN_0040e170_0()
	{
		field_0x0 = "ASCII";
		field_0x1c = 0;
		field_0x20 = 0;
	}
};

struct FUN_0040e170_1
{
	void GetTextSize(const wchar_t *param_1, const FUN_0040e170_0& param_2, int& param_3, int& param_4);
};

namespace Magic
{
namespace RenderCore
{
class VertexBuffer
{
public:
	bool Lock(void **param_1, int param_2, int param_3, int param_4);
	void Unlock();
};
class Material
{
public:
	void CommitDeviceShader();
};
}
}

struct FUN_00420960_0
{
	int field_0x0;
	int field_0x4;
	int field_0x8;
	int field_0xc;
	float field_0x10;
	Magic::RenderCore::Texture *field_0x14;
	float field_0x18;
	float field_0x1c;
	float field_0x20;
	float field_0x24;
	int field_0x28;
};

static_assert(sizeof(Magic::Base::File) == 0x20, "sizeof File");
