#pragma once

#include <math.h>
#include <stdio.h>
#include <guiddef.h>
#include <string>
#include <vector>
#include <list>
#include <map>

extern const float DAT_0098fa14;
extern const float DAT_0098fc50;

// VTABLE: SADX 0x00956bb4
class SOCController
{
public:
	enum ControllerButton
	{
		BTN_START = 0,
		BTN_UP = 1,
		BTN_DOWN = 2,
		BTN_LEFT = 3,
		BTN_RIGHT = 4,
		BTN_A = 5,
		BTN_B = 6,
		BTN_X = 7,
		BTN_Y = 8,
		BTN_LS = 9,
		BTN_RS = 10,
		AXIS_LX = 11,
		AXIS_LY = 12,
		AXIS_RX = 13,
		AXIS_RY = 14
	};
	virtual ~SOCController() {}
	virtual void Update();
	virtual bool IsPress(ControllerButton) const;
	virtual bool IsDown(ControllerButton) const;
	virtual float GetValue(ControllerButton) const;
	virtual bool VibStart(int, int);
	virtual bool VibStop();
	virtual bool Vib(int, int, double);
	virtual bool IsValid();
	virtual struct _GUID FUN_00431f00();
	virtual struct _GUID FUN_00431fa0();
private:
	char field_0x4[0x24];
};

// VTABLE: SADX 0x00956be4
class SOCControllerAll : public SOCController
{
public:
	virtual void Update() {}
	virtual bool IsPress(ControllerButton) const;
	virtual bool IsDown(ControllerButton) const;
	virtual float GetValue(ControllerButton) const { return 0.0f; }
	virtual bool VibStart(int, int) { return false; }
	virtual bool VibStop() { return false; }
	virtual bool Vib(int, int, double) { return false; }
	virtual bool IsValid() { return false; }
};

namespace Magic
{
namespace Base
{
template<class T> class Singleton;
}
}

namespace Magic
{
namespace INPUT
{
enum KEYBTN_CODE { KEYBTN_NULL = -1 };
class Mouse;
struct Keystroke;

class Controller
{
public:
	virtual ~Controller() {}
	virtual bool IsMouse() const = 0;
	virtual bool IsKeyboard() const = 0;
	virtual bool IsJoystick() const = 0;
	virtual bool IsValid() const = 0;
};

class Keyboard : public Controller
{
public:
	virtual bool IsMouse() const { return false; }
	virtual bool IsKeyboard() const { return true; }
	virtual bool IsJoystick() const { return false; }
	virtual void Initialize() = 0;
	virtual void Finalize() = 0;
	virtual void Update() = 0;
	virtual bool IsPress(KEYBTN_CODE param_1) const = 0;
	virtual bool IsRelease(KEYBTN_CODE param_1) const = 0;
	virtual bool IsLast(KEYBTN_CODE param_1) const = 0;
	virtual bool IsUp(KEYBTN_CODE param_1) const { return !IsDown(param_1); }
	virtual bool IsDown(KEYBTN_CODE param_1) const = 0;
	virtual bool GetKeystroke(Keystroke& param_1) = 0;
};

class Input
{
public:
	virtual ~Input();
	virtual void Initialize(void* param_1, void* param_2);
	virtual void Finalize();
	virtual void Update();
	virtual Mouse* GetMouse(int param_1) const;
	virtual Keyboard* GetKeyboard(int param_1) const;
};
}
}

struct FUN_0040edc0_0
{
	int field_0x0;
	int field_0x4;
};
struct FUN_0040edc0_1
{
	struct _GUID field_0x0;
	char field_0x10[0x84];
};
struct FUN_0040edc0_2
{
	FUN_0040edc0_0* FUN_0040edc0(struct _GUID param_1, int param_2, int param_3);
	std::vector<FUN_0040edc0_1> field_0x0;
};
class SOCInput
{
public:
	int WhoPress(SOCController::ControllerButton param_1);
	void SetActiveIndex(int param_1);
	int GetActiveIndex();
	SOCController::ControllerButton GetEnterButtonAssign() const;
	SOCController::ControllerButton FUN_00424a80() const;
	void Initialize(void* param_1, void* param_2);
	void Finalize();
	SOCController* GetActiveController();
	SOCController* GetController(int param_1);
	void Update();
private:
	friend class Magic::Base::Singleton<SOCInput>;
	SOCInput();
	int m_ActiveIndex;
	SOCController* m_pController[8];
	Magic::INPUT::Input* m_pInput;
	struct PDS_PERIPHERAL* m_Peri;
	int m_PeriNum;
	struct PDS_KEYBOARD* m_Keyboard;
	int m_KeyboardNum;
	struct PDS_MOUSE_INFO* m_MouseInfo;
	struct PDS_MOUSE_BUTTON* m_MouseButton;
	struct PDS_MOUSE_AXIS* m_MouseAxis;
	int m_MouseNum;
	SOCController::ControllerButton field_0x48;
};

namespace Magic
{
namespace MEDIA
{
enum AudioStat
{
	AUDIO_STAT_CLOSED = 0,
	AUDIO_STAT_OPENED = 1,
	AUDIO_STAT_STOP = 2,
	AUDIO_STAT_PREP = 3,
	AUDIO_STAT_PLAYING = 4,
	AUDIO_STAT_END = 5,
	AUDIO_STAT_PAUSE = 6
};
enum AudioPlayParam
{
	AUDIO_PLAY_DEFAULT = 0,
	AUDIO_PLAY_LOOP = 1,
	AUDIO_PLAY_AUTO_DESTROY = 2
};
enum AudioSystemType;
struct AudioSystemParam;
struct AudioParam
{
	int field_0x0;
};

class MC_Audio
{
public:
	virtual ~MC_Audio();
	virtual void Initialize() = 0;
	virtual void Finalize() = 0;
	virtual void Update() = 0;
	virtual bool Open(const std::string& param_1, const AudioParam* param_2, bool param_3) = 0;
	virtual bool OpenMem(void* param_1, int param_2, const AudioParam* param_3) = 0;
	virtual void Close() = 0;
	virtual bool Play(AudioPlayParam param_1) = 0;
	virtual bool Pause() = 0;
	virtual bool Resume() = 0;
	virtual bool Stop() = 0;
	virtual float GetPlayTime() const = 0;
	virtual float GetTotalTime() const = 0;
	virtual float GetVolume() const = 0;
	virtual void SetVolume(float param_1) = 0;
	virtual void SetPan(float param_1) = 0;
	virtual float GetPan() const = 0;
	virtual void SetSpeed(float param_1) = 0;
	virtual bool Set3DPosition(float param_1, float param_2, float param_3) = 0;
	virtual bool SetMinDistance(float param_1) = 0;
	virtual bool SetMaxDistance(float param_1) = 0;
	virtual bool SetDistanceFactor(float param_1) = 0;
	virtual AudioStat GetStat() const = 0;
	virtual AudioPlayParam GetParam() const = 0;
};

class MC_AudioSystem
{
public:
	virtual void Initialize(void* param_1, void* param_2) = 0;
	virtual void Finalize() = 0;
	virtual void Update() = 0;
	virtual MC_Audio* CreateAudio() = 0;
	virtual MC_Audio* CreateAudio(const std::string& param_1, const AudioParam* param_2) = 0;
	virtual MC_Audio* CreateAudioMem(void* param_1, int param_2, const AudioParam* param_3) = 0;
	virtual bool DestroyAudio(MC_Audio* param_1) = 0;
	virtual ~MC_AudioSystem();
};

class MC_AudioSystemFactory
{
public:
	void Destroy(MC_AudioSystem* param_1);
	MC_AudioSystem* Create(AudioSystemType param_1, const AudioSystemParam* param_2);
};
}
}

class SOCAudioSystem
{
public:
	bool IsInited();
	bool PlayPCM(int param_1);
	void StopPCM(int param_1);
	void FUN_00425b50();
	void FUN_00425ba0();
	void SetPanPCM(int param_1, int param_2);
	bool Set3DPositionPCM(int param_1, float param_2, float param_3, float param_4);
	bool Set3DMinMaxPCM(int param_1, float param_2, float param_3);
	void SetFreqencyPCM(int param_1, float param_2);
	void Initialize();
	void Finalize();
	void Update();
	bool LoadPCM(int param_1, void *param_2, int param_3, int param_4);
	bool Load3DPCM(int param_1, void *param_2, int param_3, int param_4);
	void SetVolumePCM(int param_1, int param_2);
	SOCAudioSystem();
	~SOCAudioSystem();
private:
	friend class SOCAudio;
	bool m_InitFlag;
	Magic::MEDIA::MC_Audio* m_Channel[36];
	void* wavMemPtr[36];
	int wavMemLen[36];
	Magic::MEDIA::MC_AudioSystem* m_pSubject;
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
	unsigned long GetSize() const;
	bool Open(const std::string& param_1, int param_2);
	void FUN_00435420();
	bool Seek(long param_1, int param_2);
	bool Read(void* param_1, unsigned long param_2, unsigned long* param_3);
private:
	FileImpl* m_pFile;
	std::string m_FileName;
};
template <class T> void FUN_00407240(std::vector<T*>& param_1)
{
	for (typename std::vector<T*>::iterator var1 = param_1.begin(); var1 != param_1.end(); ++var1)
	{
		delete *var1;
	}
	param_1.clear();
}
struct FileTree_t
{
	struct FileInfo_t
	{
		SystemTime_t m_CreationTime;
		SystemTime_t m_LastAccessTime;
		SystemTime_t m_LastWriteTime;
		std::string m_Name;
	};
	struct Dir_t
	{
		Dir_t();
		~Dir_t();
		std::string m_DirName;
		FileTree_t* m_pSubFileTree;
	};
	~FileTree_t();
	std::vector<FileInfo_t> m_FileInfoList;
	std::vector<Dir_t*> m_DirList;
};
class Directory
{
public:
	static void GetFileTree(const std::string& path, FileTree_t* pFileTree);
	static std::string GetCurrentModuleDirectory();
	static std::string GetCurrentWorkingDirectory();
	static void SetCurrentWorkingDirectory(const std::string& param_1);
	static int GetSpecifiedFileAttributes(const std::string& param_1);
	static bool Create(const std::string& param_1);
};
class Path
{
public:
	static std::string Normalize(const std::string& param_1);
	static std::string NormalizeSlash(const std::string& param_1, char param_2);
};
class IniFile
{
public:
	enum INI_FILE_RETURN
	{
		OP_NO_DIGIT = -1,
		OP_GET_SUCCESS = 0,
		OP_GET_FALSE = 1,
		OP_OPEN_FALSE = 2,
		OP_UN_FOUND = 3,
		OP_PARM_ERROR = 4,
		OP_OK = 5,
		OP_FALSE = 6
	};
	IniFile();
	~IniFile();
	int SetString(const std::string&, const std::string&, const std::string&);
	int OpenFile(const std::string&);
private:
	int ChkParam(const std::string&, const std::string&);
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

class CriticalSectionImpl;
class CriticalSection
{
public:
	CriticalSection();
	~CriticalSection();
	void Acquire();
	void Release();
private:
	CriticalSectionImpl* m_pImpl;
};

class TimerImpl;
class Timer
{
public:
	Timer();
	double GetAbsoluteTime() const;
private:
	TimerImpl* m_pTimer;
};
class App
{
public:
	static void* Get(const char* param_1);
};
}

namespace MATH
{
template <class T> class Vector4;
template <class T> class Matrix4;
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
// VTABLE: SADX 0x00a5cfc0
class Resource
{
public:
	Resource();
	virtual ~Resource();
	virtual int GetSize() = 0;
	virtual bool IsLoaded() const = 0;
	int GetType() const;
	int GetPool() const;
	void* GetUserData() const;
	void SetUserData(void* param_1);
protected:
	void SetType(int param_1);
	void SetPool(int param_1);
	void AddToProfiler(int param_1);
	void RemoveFromProfiler();
	int m_ResType;
	int m_ResPool;
	void* m_pUserData;
	unsigned int m_ResMask;
	std::string m_Name;
	std::string m_Path;
};

struct GRect_t
{
	GRect_t(float param_1, float param_2, float param_3, float param_4) : m_Left(param_1), m_Top(param_2), m_Right(param_3), m_Bottom(param_4) {}
	float m_Left;
	float m_Top;
	float m_Right;
	float m_Bottom;
};

class LockedSurface;
// VTABLE: SADX 0x00a5ce08
class Texture : public Resource
{
public:
	Texture();
	virtual ~Texture();
	int GetTexFlags() const;
	int GetMipmapLevelCount() const;
	virtual int GetSize();
	virtual bool IsLoaded() const;
	bool IsLocked() const;
	bool CopyFromTexture(Texture* param_1);
	bool Create(int, int, int, int, int, int, int, int);
	bool Load(void*, int, int, int, int, int);
	void Unlock();
	bool Lock(int, LockedSurface*, GRect_t*, int);
	void Unload();
	int GetFormat() const;
	int GetHeight() const;
	int GetWidth() const;
protected:
	void SetWidth(int param_1);
	void SetHeight(int param_1);
	void SetDepth(int param_1);
	void SetTexFlags(int param_1);
	void SetFormat(int);
	void SetMipmapLevelCount(int);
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
	void* GetBaseAddr() const;
	Texture* GetLockedTexture() const;
	int GetPitch() const;
	int GetTexelOffset(int param_1, int param_2) const;
	void* GetTexelAddr(int param_1, int param_2) const;
	void* m_pBaseAddr;
	int m_Pitch;
	Texture* m_pLockedTexture;
	int m_MipmapLevel;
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
	void Pause();
	void Resume();
	void SetVolume(float param_1);
	Magic::MEDIA::AudioStat GetStat() const;
	~SOCAudio();
	bool Open(const std::string& param_1);
	void Play(float param_1, int param_2);
private:
	Magic::MEDIA::MC_Audio* m_pAudio;
};

class SOCIniFile : public Magic::Base::IniFile
{
public:
	SOCIniFile() {}
	~SOCIniFile() {}
	int OpenFile(const std::string&);
};

class SOCFileStream
{
public:
	SOCFileStream();
	~SOCFileStream();
	bool ReadFile(const std::string&);
	char* GetBuffer() const;
	unsigned long GetSize() const;
private:
	char* field_0x0;
	int field_0x4;
};

// VTABLE: SADX 0x00a5b6a0
class IModule
{
public:
	virtual ~IModule() {}
	virtual void* GetFuncAddress(const std::string&) = 0;
};

// VTABLE: SADX 0x00a5b7f8
class Chrmodels : public IModule
{
public:
	Chrmodels();
	~Chrmodels();
	virtual void* GetFuncAddress(const std::string&);
};

// VTABLE: SADX 0x00a5b6ac
class Adv00Models : public IModule
{
public:
	Adv00Models();
	~Adv00Models();
	virtual void* GetFuncAddress(const std::string&);
};

// VTABLE: SADX 0x00a5b6c4
class Adv01models : public IModule
{
public:
	Adv01models();
	~Adv01models();
	virtual void* GetFuncAddress(const std::string&);
};

// VTABLE: SADX 0x00a5b6b8
class Adv01Cmodels : public IModule
{
public:
	Adv01Cmodels();
	~Adv01Cmodels();
	virtual void* GetFuncAddress(const std::string&);
};

// VTABLE: SADX 0x00a5b6d0
class Adv02Models : public IModule
{
public:
	Adv02Models();
	~Adv02Models();
	virtual void* GetFuncAddress(const std::string&);
};

// VTABLE: SADX 0x00a5b6dc
class Adv03Models : public IModule
{
public:
	Adv03Models();
	~Adv03Models();
	virtual void* GetFuncAddress(const std::string&);
};

// VTABLE: SADX 0x00a5b6e8
class BossChaos0Models : public IModule
{
public:
	BossChaos0Models();
	~BossChaos0Models();
	virtual void* GetFuncAddress(const std::string&);
};

// VTABLE: SADX 0x00a5b760
class ChaoStgGarden02MR_Daytime : public IModule
{
public:
	ChaoStgGarden02MR_Daytime();
	~ChaoStgGarden02MR_Daytime();
	virtual void* GetFuncAddress(const std::string&);
};

// VTABLE: SADX 0x00a5b7a8
class ChaoStgGarden02MR_Evening : public IModule
{
public:
	ChaoStgGarden02MR_Evening();
	~ChaoStgGarden02MR_Evening();
	virtual void* GetFuncAddress(const std::string&);
};

// VTABLE: SADX 0x00a5b7ec
class ChaoStgGarden02MR_Night : public IModule
{
public:
	ChaoStgGarden02MR_Night();
	~ChaoStgGarden02MR_Night();
	virtual void* GetFuncAddress(const std::string&);
};

class SOCSystem
{
public:
	SOCSystem();
	bool FreeIModule(IModule*);
	IModule* FUN_004035e0(const std::string&);
	void* GetFuncAddress(IModule*, char*);
};

class SOCTimer : public Magic::Base::Timer
{
public:
	int TimeGetTime() const;
};

class SOCRender
{
public:
	void SetSpecularEnable(bool param_1);
	void UIShaderSet();
	void SetDrawLoadingCount(int param_1);
	void FUN_0041b120(int param_1, int param_2);
	void SetSkipPresent(int param_1);
	void FUN_004207c0();
	void FUN_0041a370(int param_1);
	void SetWorldMatrix(const float *param_1);
	void ShaderSet();
	void SetFVF(int param_1);
	void SetDeviceShader(bool param_1);
	void CommitDeviceShader(bool param_1);
	void UnsetDeviceShader(bool param_1);
	void LoadShader();
private:
	char field_0x0[7];
	bool field_0x7;
	char field_0x8[0x2784];
	bool field_0x278c;
	char field_0x278d[0xb];
	int m_SkipCount;
	int m_LoadingCount;
	int field_0x27a0;
	int field_0x27a4;
};

// GLOBAL: SADX 0x05ab4304
// Magic::Base::Singleton<SOCTimer>::s_Instance

// GLOBAL: SADX 0x0629c338
// Magic::Base::Singleton<SOCSystem>::s_Instance

// GLOBAL: SADX 0x0629c340
// Magic::Base::Singleton<SOCAudioSystem>::s_Instance

// GLOBAL: SADX 0x0629c344
// Magic::Base::Singleton<SOCInput>::s_Instance

// GLOBAL: SADX 0x00a5b648
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::npos

// FUNCTION: SADX 0x00403000
inline class SOCSystem* FUN_00403000()
{
	return UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCSystem>::s_Instance);
}

// FUNCTION: SADX 0x00405f00
inline class SOCInput* FUN_00405f00()
{
	return UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCInput>::s_Instance);
}

// FUNCTION: SADX 0x0041a800
inline class SOCTimer* FUN_0041a800()
{
	return UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCTimer>::s_Instance);
}

namespace Magic
{
namespace Font
{
struct _FTFontInfo
{
	std::string field_0x0;
	int field_0x1c;
	int field_0x20;
	_FTFontInfo()
	{
		field_0x0 = "ASCII";
		field_0x1c = 0;
		field_0x20 = 0;
	}
};

class cFontManager
{
public:
	void GetTextSize(const wchar_t *param_1, const _FTFontInfo& param_2, int& param_3, int& param_4);
};
}
}

namespace Magic
{
namespace RenderCore
{
class InputLayout;
class ShaderGroup;
// VTABLE: SADX 0x00a5dd90
class IndexBuffer : public Resource
{
public:
	virtual ~IndexBuffer();
	int GetIndexNum() const;
	int GetIndexSize() const;
	virtual int GetSize();
	virtual bool IsLoaded() const;
	void Unload();
	bool IsLocked() const;
private:
	int m_IndexNum;
	int m_IndexSize;
	bool m_IsLocked;
};
// VTABLE: SADX 0x00a5ce20
class VertexBuffer : public Resource
{
public:
	enum PrimitiveType
	{
		PT_POINT_LIST,
		PT_LINE_LIST,
		PT_LINE_STRIP,
		PT_TRIANGLE_LIST,
		PT_TRIANGLE_STRIP,
		PT_TRIANGLE_FAN,
		PT_MAX
	};
	VertexBuffer();
	virtual ~VertexBuffer();
	PrimitiveType GetPrimitiveType() const;
	void SetPrimitiveType(PrimitiveType param_1);
	int GetVertexNum() const;
	int GetVertexSize() const;
	virtual int GetSize();
	virtual bool IsLoaded() const;
	bool Load(PrimitiveType param_1, void *param_2, int param_3, int param_4, int param_5);
	void Unload();
	bool IsLocked() const;
	bool Lock(void **param_1, int param_2, int param_3, int param_4);
	void Unlock();
private:
	PrimitiveType m_PrimitiveType;
	int m_VertexNum;
	int m_VertexSize;
	bool m_IsLocked;
};
// VTABLE: SADX 0x00a5cfd0
class ShaderStage : public Resource
{
public:
	enum StageType
	{
		VERTEX_SHADER_STAGE,
		PIXEL_SHADER_STAGE,
		STAGE_MAX
	};
	ShaderStage();
	virtual ~ShaderStage();
	int GetShaderStageType() const;
	void* GetConstTableHandle() const;
	void SetConstTableHandle(void* param_1);
	virtual bool IsLoaded() const;
protected:
	int m_ShaderStageType;
	void* m_ConstTableHandle;
	int m_ShaderCodeSize;
};
// VTABLE: SADX 0x00a5ce3c
class VertexShader : public ShaderStage
{
public:
	VertexShader();
	virtual ~VertexShader();
	bool Load(void *param_1, int param_2, int param_3);
	void Unload();
	virtual int GetSize();
};
// VTABLE: SADX 0x00a5ce30
class PixelShader : public ShaderStage
{
public:
	PixelShader();
	virtual ~PixelShader();
	bool Load(void *param_1, int param_2, int param_3);
	void Unload();
	virtual int GetSize();
};

struct SamplerState_t
{
	int m_MinFilter;
	int m_MagFilter;
	int m_MipFilter;
	int m_AddressU;
	int m_AddressV;
	int m_AddressW;
	int m_BorderColor;
};

class Sampler : public SamplerState_t
{
public:
	virtual ~Sampler();
	Texture *GetTexture() const { return m_pTexture; }
private:
	std::string m_Name;
	Texture *m_pTexture;
	int m_Index;
};

template <class T> class ShaderParam
{
public:
	std::string m_Name;
	T m_Param;
};

template <class T> class TrieShaderParam
{
public:
	typedef T *iterator;
	TrieShaderParam()
	{
		m_Size = 0;
		m_Container = new T[512]();
		root = GetNewNode();
	}
	~TrieShaderParam()
	{
		Destroy(root);
		delete[] m_Container;
	}
	iterator begin() const { return m_Container; }
	iterator end() const { return m_Container + m_Size; }
	void clear()
	{
		Destroy(root);
		root = GetNewNode();
		m_Size = 0;
	}
private:
	struct Node
	{
		Node() : field_0x200(0), field_0x204(0) { memset(field_0x0, 0, sizeof(field_0x0)); }
		Node *field_0x0[128];
		int field_0x200;
		int field_0x204;
	};
	Node *GetNewNode() { return new Node; }
	void Destroy(Node *param_1)
	{
		for (unsigned int var1 = 0; var1 < 128; var1++)
		{
			if (param_1->field_0x0[var1])
				Destroy(param_1->field_0x0[var1]);
		}
		delete param_1;
	}
	Node *root;
	T *m_Container;
	unsigned int m_Size;
};

template <class T> class ShaderParamPool
{
public:
	void Clear() { m_Params.clear(); }
	TrieShaderParam<ShaderParam<T> *> m_Params;
};

class ShaderParamData
{
public:
	void Clear()
	{
		m_BoolParamPool.Clear();
		m_IntParamPool.Clear();
		m_FloatParamPool.Clear();
		m_VectorParamPool.Clear();
		m_MatrixParamPool.Clear();
		m_SamplerParamPool.Clear();
	}
	ShaderParamPool<bool> m_BoolParamPool;
	ShaderParamPool<int> m_IntParamPool;
	ShaderParamPool<float> m_FloatParamPool;
	ShaderParamPool<MATH::Vector4<float> > m_VectorParamPool;
	ShaderParamPool<MATH::Matrix4<float> > m_MatrixParamPool;
	ShaderParamPool<Sampler *> m_SamplerParamPool;
};
// VTABLE: SADX 0x00a5ce14
class Material : public Resource
{
public:
	Material();
	virtual ~Material();
	void SetShader(VertexShader *param_1, PixelShader *param_2);
	void SetVertexShader(VertexShader *param_1);
	void SetPixelShader(PixelShader *param_1);
	void UnsetDeviceShader();
	void SetDeviceShader();
	virtual int GetSize();
	virtual bool IsLoaded() const;
protected:
	void ClearSampler(int param_1);
private:
	int m_MaterialState;
	int m_AlphaRef;
	ShaderParamData m_ShaderParamData[2];
	VertexShader *m_pVertexShader;
	PixelShader *m_pPixelShader;
};
// VTABLE: SADX 0x00a5cff0
class ResourceProfiler
{
public:
	ResourceProfiler();
	virtual ~ResourceProfiler();
	void AddResource(Resource *param_1, int param_2);
	void RemoveResource(Resource *param_1);
private:
	std::list<Resource *> m_pResources[11];
};
class RenderDevice
{
public:
	virtual void FUN_0040ca40() = 0;
	virtual void FUN_00920eb0() = 0;
	virtual void FUN_00920b60() = 0;
	virtual void FUN_0091fc70() = 0;
	virtual void FUN_0091fc60() = 0;
	virtual void FUN_0091fc50() = 0;
	virtual void FUN_0091fc10() = 0;
	virtual void FUN_00920960() = 0;
	virtual void FUN_0091e250() = 0;
	virtual void FUN_0091e240() = 0;
	virtual void FUN_0091e360() = 0;
	virtual void FUN_0091e330() = 0;
	virtual void FUN_0091e220() = 0;
	virtual void FUN_0091e260() = 0;
	virtual void DrawPrimitive(InputLayout *param_1, VertexBuffer *param_2, int param_3, int param_4, IndexBuffer *param_5, int param_6, int param_7) = 0;
	virtual void FUN_0091e1c0() = 0;
	virtual void FUN_0091e3d0() = 0;
	virtual void FUN_0091e2b0() = 0;
	virtual void FUN_0091e5c0() = 0;
	virtual void FUN_009200d0() = 0;
	virtual void FUN_009206c0(int param_1, int param_2) = 0;
	virtual void FUN_00920240() = 0;
	virtual void FUN_00920920() = 0;
	virtual void FUN_0091faa0() = 0;
	virtual void FUN_00920060() = 0;
	virtual void FUN_0091fb30() = 0;
	virtual void FUN_0091fda0() = 0;
	virtual void FUN_0091fd60() = 0;
	virtual void FUN_0091fb10() = 0;
	virtual void FUN_0091fd10() = 0;
	virtual void FUN_0091ffb0() = 0;
	virtual void FUN_0091ff40() = 0;
	virtual void FUN_0091feb0() = 0;
	virtual void FUN_0091fb20() = 0;
	virtual void FUN_0091fe50() = 0;
	virtual void LockShader(const ShaderGroup &param_1) = 0;
	virtual void UnlockShader() = 0;
	virtual bool IsShaderLocked() const = 0;
	virtual VertexShader *GetVertexShader() const = 0;
	virtual void SetVertexShader(VertexShader *param_1) = 0;
	virtual void UnsetVertexShader() = 0;
	virtual PixelShader *GetPixelShader() const = 0;
	virtual void SetPixelShader(PixelShader *param_1) = 0;
	virtual void UnsetPixelShader() = 0;
	virtual void GetShader(ShaderGroup &param_1) const = 0;
	virtual void SetShader(VertexShader *param_1, PixelShader *param_2) = 0;
	virtual void SetShader(const ShaderGroup &param_1) = 0;
	virtual void UnsetShader() = 0;
	virtual void FUN_0091ee10() = 0;
	virtual void FUN_0091ea10() = 0;
	virtual void FUN_0091ea60() = 0;
	virtual void FUN_0091eab0() = 0;
	virtual void FUN_0091eb00() = 0;
	virtual void FUN_0091eb50() = 0;
	virtual void FUN_0091efe0() = 0;
	virtual void FUN_0091f110() = 0;
	virtual void FUN_0091f190() = 0;
	virtual void FUN_0091f210() = 0;
	virtual void FUN_0091f2d0() = 0;
	virtual void FUN_0091f390() = 0;
	virtual void FUN_0091e900() = 0;
	virtual void FUN_009209b0() = 0;
	virtual void FUN_00920a80() = 0;
	virtual void FUN_00920a10() = 0;
	virtual void FUN_00920660() = 0;
	virtual void BuildMipmaps(Texture *param_1) = 0;
	virtual void FUN_0091fb00() = 0;
	virtual void FUN_0092a470() = 0;
	virtual void FUN_0092a2c0() = 0;
	virtual bool LoadVertexBuffer(VertexBuffer *param_1, void *param_2, int param_3, int param_4, int param_5) = 0;
	virtual void UnloadVertexBuffer(VertexBuffer *param_1) = 0;
	virtual bool LockVertexBuffer(VertexBuffer *param_1, void **param_2, int param_3, int param_4, int param_5) = 0;
	virtual void UnlockVertexBuffer(VertexBuffer *param_1) = 0;
	virtual void FUN_0092a0e0() = 0;
	virtual void UnloadIndexBuffer(IndexBuffer *param_1) = 0;
	virtual void FUN_0092a3d0() = 0;
	virtual void FUN_0092a090() = 0;
	virtual bool CreateTexture(Texture *param_1, int param_2, int *param_3, int *param_4, int *param_5, int *param_6, int *param_7, int *param_8, int *param_9) = 0;
	virtual bool LoadTexture(Texture *param_1, int param_2, void *param_3, int param_4, int *param_5, int *param_6, int *param_7, int *param_8, int *param_9, int *param_10) = 0;
	virtual void UnloadTexture(Texture *param_1) = 0;
	virtual bool LockTexture(Texture *param_1, int param_2, void **param_3, int *param_4, GRect_t *param_5, int param_6) = 0;
	virtual void UnlockTexture(Texture *param_1) = 0;
	virtual int GetLockedTexelOffset(Texture *param_1, int param_2, int param_3, int param_4, int param_5) = 0;
	virtual bool LoadVertexShader(VertexShader *param_1, void *param_2, int param_3, int param_4) = 0;
	virtual void UnloadVertexShader(VertexShader *param_1) = 0;
	virtual bool LoadPixelShader(PixelShader *param_1, void *param_2, int param_3, int param_4) = 0;
	virtual void UnloadPixelShader(PixelShader *param_1) = 0;
	ResourceProfiler *GetResourceProfiler()
	{
		return m_pResourceProfiler;
	}
protected:
	int m_ShaderLockCounter;
	ResourceProfiler *m_pResourceProfiler;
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
