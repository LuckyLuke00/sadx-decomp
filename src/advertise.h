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

namespace Magic
{
namespace INPUT
{
class Input;
}
}

#pragma pack(push, 4)
// DIFF: type: the packing is inferred, since the exe allocates 0x24 bytes for a SOCController, which holds doubles.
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
	SOCController(Magic::INPUT::Input* param_1, int param_2);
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
protected:
	SOCController() {}
private:
	Magic::INPUT::Input* m_pInput;
	int m_ControllerIndex;
	bool m_bTimeLapse;
	double m_VibTime;
	double m_VibStartTime;
	int m_PreVibSpeed;
};

// VTABLE: SADX 0x00956be4
class SOCControllerAll : public SOCController
{
public:
	virtual void Update() {}
	virtual bool IsPress(ControllerButton) const;
	virtual bool IsDown(ControllerButton) const;
	// FUNCTION: SADX 0x004248f0
	virtual float GetValue(ControllerButton) const { return 0.0f; }
	virtual bool VibStart(int, int) { return false; }
	virtual bool VibStop() { return false; }
	// FUNCTION: SADX 0x00424900
	virtual bool Vib(int, int, double) { return false; }
	virtual bool IsValid() { return false; }
private:
	int field_0x24;
};
#pragma pack(pop)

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
enum JOYBTN_CODE { JOYBTN_NULL = -1 };
enum MOUSEBTN_CODE { MOUSEBTN_LB = 0, MOUSEBTN_RB = 1, MOUSEBTN_MB = 2 };
class Mouse;
class Keyboard;
class Joystick;
class InputImpl;
struct Keystroke;

class IPoint
{
public:
	IPoint() {}
	IPoint(float param_1, float param_2) : x(param_1), y(param_2) {}
	IPoint(const IPoint& param_1) : x(param_1.x), y(param_1.y) {}
	static const IPoint ZERO;
	static const IPoint NIL;
private:
	float x;
	float y;
};

// VTABLE: SADX 0x00a5c9ec
class Controller
{
public:
	Controller(int param_1) : m_ControllerIndex(param_1) {}
	virtual ~Controller() {}
	Keyboard* ToKeyboard() const;
	Joystick* ToJoystick() const;
	virtual bool IsMouse() const = 0;
	virtual bool IsKeyboard() const = 0;
	virtual bool IsJoystick() const = 0;
	virtual bool IsValid() const = 0;
private:
	int m_ControllerIndex;
};

class Mouse : public Controller
{
public:
	Mouse(int param_1) : Controller(param_1) {}
	virtual bool IsMouse() const { return true; }
	virtual bool IsKeyboard() const { return false; }
	virtual bool IsJoystick() const { return false; }
	virtual void Initialize() = 0;
	virtual void Finalize() = 0;
	virtual void Update() = 0;
	virtual bool IsPress(MOUSEBTN_CODE param_1) const = 0;
	virtual bool IsRelease(MOUSEBTN_CODE param_1) const = 0;
	virtual bool IsLast(MOUSEBTN_CODE param_1) const = 0;
	// FUNCTION: SADX 0x0040af70
	virtual bool IsUp(MOUSEBTN_CODE param_1) const { return !IsDown(param_1); }
	virtual bool IsDown(MOUSEBTN_CODE param_1) const = 0;
	virtual int GetLX() const = 0;
	virtual int GetLY() const = 0;
	virtual int GetLZ() const = 0;
	virtual void GetPos(int& param_1, int& param_2) const = 0;
	virtual IPoint GetNormalPos() const = 0;
};

class Keyboard : public Controller
{
public:
	Keyboard(int param_1) : Controller(param_1) {}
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

class Joystick : public Controller
{
public:
	Joystick(int param_1) : Controller(param_1) {}
	virtual bool IsMouse() const { return false; }
	virtual bool IsKeyboard() const { return false; }
	virtual bool IsJoystick() const { return true; }
	virtual void Initialize() = 0;
	virtual void Finalize() = 0;
	virtual void Update() = 0;
	virtual bool IsPress(JOYBTN_CODE param_1) const = 0;
	virtual bool IsRelease(JOYBTN_CODE param_1) const = 0;
	virtual bool IsLast(JOYBTN_CODE param_1) const = 0;
	virtual bool IsUp(JOYBTN_CODE param_1) const { return !IsDown(param_1); }
	virtual bool IsDown(JOYBTN_CODE param_1) const = 0;
	virtual float GetValue(JOYBTN_CODE param_1) const { return 0.0f; }
	// FUNCTION: SADX 0x0040adc0
	virtual IPoint GetPos(JOYBTN_CODE param_1) const { return IPoint::ZERO; }
	// FUNCTION: SADX 0x0040ade0
	virtual bool VibStart(int param_1, int param_2) { return false; }
	virtual bool VibStop() { return false; }
	virtual struct _GUID FUN_009266c0() const = 0;
	virtual struct _GUID FUN_009265f0() const = 0;
};

// VTABLE: SADX 0x00a5c9b0
class Input
{
public:
	Input();
	virtual ~Input();
	virtual void Initialize(void* param_1, void* param_2);
	virtual void Finalize();
	virtual void Update();
	virtual Mouse* GetMouse(int param_1) const;
	virtual Keyboard* GetKeyboard(int param_1) const;
	virtual Joystick* GetJoystick(int param_1) const;
	virtual Controller* GetController(int param_1) const;
	virtual void WndProc(void* param_1, unsigned int param_2, unsigned int param_3, long param_4);
	virtual int GetMouseNum() const;
	virtual int GetKeyboardNum() const;
	virtual int GetJoystickNum() const;
	virtual bool IsMouseConnected(int param_1) const;
	virtual bool IsKeyboardConnected(int param_1) const;
	virtual bool IsJoystickConnected(int param_1) const;
private:
	InputImpl* m_pInputImpl;
};
}
}

struct FUN_0040edc0_0
{
	int field_0x0;
	int field_0x4;
	int field_0x8;
};
struct FUN_0040edc0_1
{
	struct _GUID field_0x0;
	FUN_0040edc0_0 field_0x10[11];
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
	void PeripheralInit(struct PDS_PERIPHERAL* param_1, int param_2);
	void PeripheralFinish();
	void KeyboardInit(struct PDS_KEYBOARD* param_1, int param_2);
	void KeyboardFinish();
	void MouseInit(struct PDS_MOUSE_INFO* param_1, struct PDS_MOUSE_BUTTON* param_2, struct PDS_MOUSE_AXIS* param_3, int param_4);
	void MouseFinish();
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
	FileImpl();
	~FileImpl();
	bool Open(const std::string& param_1, int param_2);
	bool Close();
	bool Read(void* param_1, unsigned long param_2, unsigned long* param_3);
	bool Write(const void* param_1, unsigned long param_2, unsigned long* param_3);
	bool Seek(long param_1, int param_2);
	bool GetEof() const;
	unsigned long GetSize() const;
	static bool Remove(const std::string& param_1);
private:
	FILE* m_pFile;
};
class File
{
public:
	enum FILE_OPEN_ENUM
	{
		FO_CREATE,
		FO_READ,
		FO_WRITE,
		FO_APPEND,
		FO_READ_WRITE
	};
	enum FILE_SEEK_ENUM
	{
		FSEEK_SET,
		FSEEK_CUR,
		FSEEK_END
	};
	File();
	~File();
	bool Open(const std::string& param_1, int param_2);
	bool Close();
	bool Read(void* param_1, unsigned long param_2, unsigned long* param_3);
	bool Write(const void* param_1, unsigned long param_2, unsigned long* param_3);
	bool Seek(long param_1, int param_2);
	bool GetEof() const;
	unsigned long GetSize() const;
	static bool Remove(const std::string& param_1);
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

class MutexImpl;
class Mutex
{
public:
	Mutex(const std::string& param_1, bool param_2);
	~Mutex();
private:
	MutexImpl* m_pImpl;
};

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

class Stream
{
public:
	Stream() : m_Buf(NULL), m_BufReader(NULL), m_BufWriter(NULL), m_Capacity(0) {}
	Stream(unsigned long param_1);
	~Stream();
	unsigned long Size() const;
	unsigned char* GetBuffer() const;
	bool WriteByte(const unsigned char* param_1, unsigned long param_2);
private:
	bool Malloc(unsigned long param_1);
	void Free();
	bool WriteImpl(const void* param_1, unsigned long param_2, unsigned long param_3);
	unsigned char* m_Buf;
	unsigned char* m_BufReader;
	unsigned char* m_BufWriter;
	unsigned long m_Capacity;
};
class FileStream
{
public:
	FileStream();
	~FileStream();
	bool ReadFile(const std::string& param_1);
	void ReleaseStream();
	void* GetBuffer() const;
	unsigned long GetSize() const;
private:
	Stream* m_pFileStream;
};
void SwapMemory(void *param_1, const void *param_2, int param_3, int param_4);

class TimerImpl;
class Timer
{
public:
	Timer();
	~Timer();
	double GetAbsoluteTime() const;
private:
	TimerImpl* m_pTimer;
};
class App
{
public:
	static void Set(const char* param_1, void* param_2);
	static void* Get(const char* param_1);
};
}

namespace MATH
{
class Math
{
public:
	static const float FLOAT_EPSILON;
	template<class T> static T AngleUniform(T param_1)
	{
		param_1 = (T)fmod(param_1, DAT_0098fc50);
		return param_1 >= 0.0 ? param_1 : param_1 + DAT_0098fc50;
	}
};
// PLACEHOLDER: UNKNOWN_SQUARE_INLINE: square of one vector member, kept as a function because the exe stores each square before it adds it.
template <class T> inline T UNKNOWN_SQUARE_INLINE(T param_1)
{
	return param_1 * param_1;
}
template <int N, class T> class Vector
{
public:
	operator const T*() const { return (const T*)this; }
	operator T*() { return (T*)this; }
	T LengthSquared() const
	{
		const T* var1 = *this;
		T var2 = 0;
		for (int var3 = 0; var3 < N; var3++)
		{
			var2 += UNKNOWN_SQUARE_INLINE(var1[var3]);
		}
		return var2;
	}
	T Length() const
	{
		const T* var1 = *this;
		T var2 = 0;
		for (int var3 = 0; var3 < N; var3++)
		{
			var2 += UNKNOWN_SQUARE_INLINE(var1[var3]);
		}
		return sqrt(var2);
	}
	T Normalize()
	{
		T* var1 = *this;
		T var2 = Length();
		if (var2 > Math::FLOAT_EPSILON)
		{
			T var3 = (T)1.0 / var2;
			for (int var4 = 0; var4 < N; var4++)
			{
				var1[var4] *= var3;
			}
		}
		else
		{
			var2 = (T)0.0;
			for (int var4 = 0; var4 < N; var4++)
			{
				var1[var4] = var2;
			}
		}
		return var2;
	}
};
template <class T> class Vector3 : public Vector<3, T>
{
public:
	Vector3() {}
	Vector3(T param_1, T param_2, T param_3) : x(param_1), y(param_2), z(param_3) {}
	Vector3(T param_1) { x = y = z = param_1; }
	T x;
	T y;
	T z;
};
template <class T> class Vector4 : public Vector<4, T>
{
public:
	Vector4() {}
	Vector4(T param_1, T param_2, T param_3, T param_4) : x(param_1), y(param_2), z(param_3), w(param_4) {}
	Vector4(const Vector3<T>& param_1, T param_2) : x(param_1.x), y(param_1.y), z(param_1.z), w(param_2) {}
	void Set(T param_1, T param_2, T param_3, T param_4)
	{
		x = param_1;
		y = param_2;
		z = param_3;
		w = param_4;
	}
	void Homogenize()
	{
		if (w != (T)0.0)
		{
			T var1 = (T)1.0 / w;
			x *= var1;
			y *= var1;
			z *= var1;
		}
	}
	T x;
	T y;
	T z;
	T w;
};
template <class T> class Matrix4
{
public:
	Matrix4();
	Matrix4(T param_1, T param_2, T param_3, T param_4, T param_5, T param_6, T param_7, T param_8, T param_9, T param_10, T param_11, T param_12, T param_13, T param_14, T param_15, T param_16);
	T& operator()(int param_1, int param_2);
	union
	{
		T m[4][4];
		T m2[16];
	};
};
template <class T> Matrix4<T>::Matrix4()
{
}
template <class T> Matrix4<T>::Matrix4(T param_1, T param_2, T param_3, T param_4, T param_5, T param_6, T param_7, T param_8, T param_9, T param_10, T param_11, T param_12, T param_13, T param_14, T param_15, T param_16)
{
	m[0][0] = param_1;
	m[0][1] = param_2;
	m[0][2] = param_3;
	m[0][3] = param_4;
	m[1][0] = param_5;
	m[1][1] = param_6;
	m[1][2] = param_7;
	m[1][3] = param_8;
	m[2][0] = param_9;
	m[2][1] = param_10;
	m[2][2] = param_11;
	m[2][3] = param_12;
	m[3][0] = param_13;
	m[3][1] = param_14;
	m[3][2] = param_15;
	m[3][3] = param_16;
}
template <class T> T& Matrix4<T>::operator()(int param_1, int param_2)
{
	return m[param_1][param_2];
}
template <class T> Vector3<T> Normalize(const Vector3<T>& param_1)
{
	T var1 = param_1.Length();
	if (var1 > Math::FLOAT_EPSILON)
	{
		var1 = (T)1.0 / var1;
		return Vector3<T>(param_1.x * var1, param_1.y * var1, param_1.z * var1);
	}
	return Vector3<T>(0);
}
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
struct SamplerState_t
{
	SamplerState_t()
	{
		m_MinFilter = 2;
		m_MagFilter = 2;
		m_MipFilter = 2;
		m_AddressU = 2;
		m_AddressV = 2;
		m_AddressW = 2;
		m_BorderColor = 0;
	}
	int m_MinFilter;
	int m_MagFilter;
	int m_MipFilter;
	int m_AddressU;
	int m_AddressV;
	int m_AddressW;
	int m_BorderColor;
};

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
	bool CreateRenderTarget(int param_1, int param_2, int param_3, int param_4);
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
	struct _GUID field_0x4;
	int field_0x14;
};

struct FUN_00412290_0
{
	int FUN_00412290(struct _GUID param_1);
	int field_0x0;
	int field_0x4;
	int field_0x8;
	int field_0xc;
	char* field_0x10;
	int field_0x14;
	char* field_0x18;
	int field_0x1c;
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

struct FUN_00433e60_0
{
	unsigned int field_0x0;
	unsigned int field_0x4;
	unsigned long field_0x8;
	int field_0xc;
};

struct PaletteEntry_t
{
	unsigned char peRed;
	unsigned char peGreen;
	unsigned char peBlue;
	unsigned char peFlags;
};

struct PaletteInfo
{
	int index;
	struct PaletteEntry_t palette[16];
	int colorNumber;
};

struct _D3DRECT
{
	long x1;
	long y1;
	long x2;
	long y2;
};

struct _D3DMATERIAL9
{
	struct _D3DCOLORVALUE Diffuse;
	struct _D3DCOLORVALUE Ambient;
	struct _D3DCOLORVALUE Specular;
	struct _D3DCOLORVALUE Emissive;
	float Power;
};

struct _sSTVERTEXSTREAM
{
	Magic::RenderCore::VertexBuffer *field_0x0;
	unsigned int field_0x4;
	unsigned int field_0x8;
	unsigned int field_0xc;
	unsigned long field_0x10;
	FUN_00433e60_0 *field_0x14;
	int field_0x18;
	const char *field_0x1c;
	int field_0x20;
};

class SOCMath
{
public:
	SOCMath() {}
	void MatrixIdentity(Magic::MATH::Matrix4<float>* param_1);
	void MatrixPerspectiveFovLH(Magic::MATH::Matrix4<float>* param_1, float param_2, float param_3, float param_4, float param_5);
	void Vec3Project(Magic::MATH::Vector3<float>* param_1, const Magic::MATH::Vector3<float>* param_2, const _SOCViewport* param_3, const Magic::MATH::Matrix4<float>* param_4, const Magic::MATH::Matrix4<float>* param_5, const Magic::MATH::Matrix4<float>* param_6);
	void MatrixInverse(Magic::MATH::Matrix4<float>* param_1, float* param_2, const Magic::MATH::Matrix4<float>* param_3);
	void Vec3Normalize(Magic::MATH::Vector3<float>* param_1, const Magic::MATH::Vector3<float>* param_2);
	float Vec3LengthSq(const Magic::MATH::Vector3<float>* param_1);
};

class SOCRender
{
public:
	SOCRender();
	~SOCRender();
	void SetLightEnable(bool param_1);
	void SetColorVertexEnable(bool param_1);
	void SetSpecularEnable(bool param_1);
	void SetSamplerState(int param_1, int param_2);
	void SetTexture(int param_1, void *param_2);
	void SetFogType(int param_1);
	void SetFogColor(int param_1);
	void SetFogStart(float param_1);
	void SetFogEnd(float param_1);
	void SetFogDensity(float param_1);
	void SetAlphaOP(int param_1);
	void SetTexCoordIndex(int param_1);
	void SetTexMaterial(Magic::MATH::Matrix4<float>& param_1);
	void SetTexTransformEnable(int param_1);
	void GetViewport(struct _SOCViewport *param_1);
	void Clear(unsigned int param_1, const struct _D3DRECT *param_2, unsigned int param_3, unsigned long param_4, float param_5, unsigned int param_6);
	void SetSkipPresent(int param_1);
	void SetDrawLoadingCount(int param_1);
	void BeginScene();
	void EndScene();
	void Present();
	void SetPaletteEnable(int param_1);
	void SetCurrentTexturePalette(unsigned int param_1);
	void SetUseBaseColorEnable(bool param_1);
	void SetBaseColorBlendEnable(bool param_1);
	void SetSecondTex(Magic::RenderCore::Texture *param_1);
	void SetUseSecnodTexEnable(bool param_1);
	void SetUseRatioColorEnable(bool param_1);
	void SetDeviceShader(bool param_1);
	void CommitDeviceShader(bool param_1);
	void UnsetDeviceShader(bool param_1);
	void SetFVF(int param_1);
	void FUN_007f25a0(int param_1);
	void DrawPrimitiveDirectly(int param_1, int param_2, int param_3, void* param_4, int param_5);
	void SetPaletteEntries(int param_1, struct PaletteEntry_t *param_2, int param_3);
	void CreateRenderTarget();
	void InitPalette();
	void LoadFont();
	void LoadCommonTexture();
	void FUN_0041a370(int param_1);
	void FUN_0041a380();
	void SetWorldMatrix(Magic::MATH::Matrix4<float>& param_1);
	void SetProjectionMatrix(Magic::MATH::Matrix4<float>& param_1);
	void GetProjectionMatrix(Magic::MATH::Matrix4<float>& param_1);
	void SetFogEnable(bool param_1);
	void SetAmbientLight(int param_1);
	void FUN_004199f0(float param_1);
	void FUN_0041ad90(NJS_COLOR param_1);
	void FUN_0041ae30(NJS_COLOR param_1);
	void FUN_0041aed0(NJS_COLOR param_1);
	void SetMaterial(struct _D3DMATERIAL9 *param_1);
	void SetViewMatrix(Magic::MATH::Matrix4<float>& param_1);
	void SetMaterialSourceEnable(int param_1, bool param_2);
	void SetViewport(const struct _SOCViewport *param_1);
	void SetBaseColor(int param_1);
	void SetViewPortWH(int param_1, int param_2);
	void UIShaderSet();
	void SetLight(int param_1, struct _D3DLIGHT9 *param_2);
	void LightEnable(int param_1, bool param_2);
	void ShaderSet();
	void LoadShader();
	void FUN_0041a6c0();
	void FUN_0041a7f0();
	void FUN_00420420();
	bool FUN_004207c0();
	bool FUN_004207f0();
private:
	bool m_bLightEnable;
	bool m_bMaterialEnable[4];
	bool m_bColorVertex;
	bool m_bSpecularEnable;
	bool m_bFogEnable;
	int m_FogColor;
	float m_FogDensity;
	float m_FogEnd;
	float m_FogStart;
	int m_FogType;
	std::map<int, struct _D3DLIGHT9> m_Lights;
	std::map<int, bool> m_LightsEnable;
	struct _D3DMATERIAL9 m_Material;
	NJS_COLOR field_0x80;
	NJS_COLOR field_0x84;
	NJS_COLOR field_0x88;
	Magic::MATH::Matrix4<float> m_matWorld;
	Magic::MATH::Matrix4<float> m_matProjection;
	Magic::MATH::Matrix4<float> m_matView;
	Magic::RenderCore::SamplerState_t m_SamplerState;
	void *m_pTex;
	int m_ViewPortW;
	int m_ViewPortH;
	struct _SOCViewport m_ViewPort;
	struct PaletteInfo m_Palettes[128];
	Magic::RenderCore::Texture *m_pPaletteTexs[128];
	bool m_bPaletteEnable;
	int m_fAlphaOP;
	int m_UISamplerFilter;
	int m_SkipCount;
	int m_LoadingCount;
	bool m_bUseSamplerFilterEnable;
	int field_0x27a4;
};

// GLOBAL: SADX 0x05ab4304
// Magic::Base::Singleton<SOCTimer>::s_Instance

// GLOBAL: SADX 0x0629c338
// Magic::Base::Singleton<SOCSystem>::s_Instance

// GLOBAL: SADX 0x0629c340
// Magic::Base::Singleton<SOCAudioSystem>::s_Instance

// GLOBAL: SADX 0x05ad9674
// Magic::Base::Singleton<SOCMath>::s_Instance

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

// FUNCTION: SADX 0x004272f0
inline class SOCMath* FUN_004272f0()
{
	return UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCMath>::s_Instance);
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
	_FTFontInfo() {}
	_FTFontInfo(const char *param_1, int param_2 = 0, int param_3 = 0)
	{
		field_0x0 = param_1;
		field_0x1c = param_2;
		field_0x20 = param_3;
	}
	bool operator==(const _FTFontInfo& param_1) const
	{
		return field_0x0 == param_1.field_0x0 && field_0x1c == param_1.field_0x1c && field_0x20 == param_1.field_0x20;
	}
};

struct _FTFontTexUVInfo
{
	unsigned int field_0x0;
	class Magic::RenderCore::Texture *field_0x4;
	float field_0x8;
	float field_0xc;
	float field_0x10;
	float field_0x14;
	int field_0x18;
	int field_0x1c;
};

class cFontManager;
struct FTFontTexInfo
{
	FTFontTexInfo()
	{
		field_0x0 = 0;
		field_0x4 = field_0x8 = field_0xc = 0;
	}
	~FTFontTexInfo() { field_0x0 = 0; }
	int field_0x0;
	int field_0x4;
	int field_0x8;
	int field_0xc;
};
class cFontTex
{
public:
	cFontTex(const _FTFontInfo& param_1, cFontManager *param_2);
	~cFontTex() { ClearAll(); }
	void ClearAll();
	// PLACEHOLDER: UNKNOWN_GET_UV_INFO_INLINE: the name of this small lookup method is unknown.
	_FTFontTexUVInfo *UNKNOWN_GET_UV_INFO_INLINE(const int& param_1)
	{
		std::map<int, _FTFontTexUVInfo *>::iterator var1 = field_0x34.find(param_1);
		if (var1 != field_0x34.end())
		{
			return var1->second;
		}
		FTFontTexInfo var2;
		return NULL;
	}
	_FTFontInfo field_0x0;
	std::vector<FTFontTexInfo *> field_0x24;
	std::map<int, _FTFontTexUVInfo *> field_0x34;
	cFontManager *field_0x44;
};

class cFontManager
{
public:
	cFontManager();
	~cFontManager();
	void LoadFontFromMem(const char *param_1, unsigned long param_2, const char *param_3, const char *param_4);
	_FTFontTexUVInfo *GetFontTexInfo(int param_1, const _FTFontInfo& param_2);
	void GetTextSize(const wchar_t *param_1, const _FTFontInfo& param_2, int& param_3, int& param_4);
private:
	void LoadFontFromMem(const char *param_1, unsigned long param_2, const char *param_3, void *param_4, unsigned long param_5);
	std::vector<cFontTex *> field_0x0;
	class Magic::RenderCore::Texture *field_0x10;
	int field_0x14;
	int field_0x18;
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
struct RenderDeviceInitInfo_t
{
	bool m_IsWindow;
	int m_BackBufferWidth;
	int m_BackBufferHeight;
	int m_BackBufferFormat;
	int m_DepthStencilFormat;
	int m_MultiSampleType;
	bool m_IsVSyn;
};
struct MultiRenderTargets_t
{
	MultiRenderTargets_t(Texture *param_1 = 0, Texture *param_2 = 0, Texture *param_3 = 0, Texture *param_4 = 0, Texture *param_5 = 0) : m_RenderTarget0(param_1), m_RenderTarget1(param_2), m_RenderTarget2(param_3), m_RenderTarget3(param_4), m_DepthStencil(param_5) {}
	Texture *m_RenderTarget0;
	Texture *m_RenderTarget1;
	Texture *m_RenderTarget2;
	Texture *m_RenderTarget3;
	Texture *m_DepthStencil;
};
struct InputElementDesc_t
{
	int m_StreamIndex;
	int m_Offset;
	int m_Format;
	int m_Method;
	int m_SemanticName;
	int m_SemanticIndex;
	int GetSize() const;
};
// VTABLE: SADX 0x00a5ce2c
class InputLayout
{
public:
	InputLayout();
	virtual ~InputLayout();
	bool Load(InputElementDesc_t *param_1);
	void Unload();
	bool IsLoaded() const;
	int GetUniqueID() const;
	void *GetUserData() const;
	void SetUserData(void *param_1);
protected:
	void AddElement(const InputElementDesc_t &param_1);
	void Clear();
private:
	std::vector<InputElementDesc_t> m_InputElements;
	void *m_pData;
	int m_StreamCount;
	int m_StreamSize[3];
	int field_0x28;
};
class VideoDevice
{
public:
	virtual ~VideoDevice() {}
	virtual int GetDisplayWidth() const = 0;
	virtual int GetDisplayHeight() const = 0;
	virtual int GetDisplayFormat() const = 0;
	virtual bool IsWideScreen() const = 0;
	virtual float GetRefreshRate() const = 0;
};

class RenderDevice
{
public:
	virtual ~RenderDevice() {}
	virtual void FUN_00920eb0() = 0;
	virtual void FUN_00920b60() = 0;
	virtual void FUN_0091fc70() = 0;
	virtual void FUN_0091fc60() = 0;
	virtual void FUN_0091fc50() = 0;
	virtual void GetRenderDeviceInitInfo(RenderDeviceInitInfo_t *param_1) = 0;
	virtual void FUN_00920960() = 0;
	virtual void BeginFrame() = 0;
	virtual void EndFrame() = 0;
	virtual void BeginRenderToTargets(const MultiRenderTargets_t &param_1) = 0;
	virtual void EndRenderToTargets(bool param_1) = 0;
	virtual void Present() = 0;
	virtual void ClearFrameBuffer(unsigned int param_1, unsigned int param_2, float param_3, unsigned int param_4) = 0;
	virtual void DrawPrimitive(InputLayout *param_1, VertexBuffer *param_2, int param_3, int param_4, IndexBuffer *param_5, int param_6, int param_7) = 0;
	virtual void FUN_0091e1c0() = 0;
	virtual void FUN_0091e3d0() = 0;
	virtual void FUN_0091e2b0() = 0;
	virtual void DrawPrimitiveDirectly(InputLayout *param_1, int param_2, int param_3, void *param_4, int param_5) = 0;
	virtual void GetRenderState(unsigned int param_1, unsigned int *param_2) = 0;
	virtual void SetRenderState(unsigned int param_1, unsigned int param_2) = 0;
	virtual void GetRenderStateRaw(unsigned int param_1, unsigned int *param_2) = 0;
	virtual void SetRenderStateRaw(unsigned int param_1, unsigned int param_2) = 0;
	virtual void FUN_0091faa0() = 0;
	virtual Magic::MATH::Vector4<float> GetViewport() = 0;
	virtual void SetViewport(const Magic::MATH::Vector4<float> &param_1) = 0;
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
	virtual void ShaderSetConstant(int param_1, int param_2, const bool *param_3, int param_4) = 0;
	virtual void ShaderSetConstant(int param_1, int param_2, const int *param_3, int param_4) = 0;
	virtual void ShaderSetConstant(int param_1, int param_2, const float *param_3, int param_4) = 0;
	virtual void ShaderSetConstant(int param_1, int param_2, const Magic::MATH::Vector4<float> *param_3) = 0;
	virtual void ShaderSetConstant(int param_1, int param_2, const Magic::MATH::Matrix4<float> *param_3) = 0;
	virtual void ShaderSetConstant(int param_1, int param_2, Texture *param_3, const SamplerState_t &param_4) = 0;
	virtual void ShaderSetConstant(ShaderStage *param_1, const char *param_2, bool param_3, void *&param_4) = 0;
	virtual void ShaderSetConstant(ShaderStage *param_1, const char *param_2, int param_3, void *&param_4) = 0;
	virtual void ShaderSetConstant(ShaderStage *param_1, const char *param_2, float param_3, void *&param_4) = 0;
	virtual void ShaderSetConstant(ShaderStage *param_1, const char *param_2, const Magic::MATH::Vector4<float> &param_3, void *&param_4) = 0;
	virtual void ShaderSetConstant(ShaderStage *param_1, const char *param_2, const Magic::MATH::Matrix4<float> &param_3, void *&param_4) = 0;
	virtual void ShaderSetConstant(ShaderStage *param_1, const char *param_2, Sampler *param_3, void *&param_4, int &param_5) = 0;
	virtual void FUN_0091e900() = 0;
	virtual void FUN_009209b0() = 0;
	virtual bool CheckDeviceLost(void (*param_1)(void), void (*param_2)(void)) = 0;
	virtual void FUN_00920a10(void (*param_1)(void), void (*param_2)(void)) = 0;
	virtual void FUN_00920660() = 0;
	virtual void BuildMipmaps(Texture *param_1) = 0;
	virtual void FUN_0091fb00() = 0;
	virtual bool LoadInputLayout(InputLayout *param_1, InputElementDesc_t *param_2) = 0;
	virtual void UnloadInputLayout(InputLayout *param_1) = 0;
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
	virtual bool CopyTextureFromBackBuffer(Texture *param_1) = 0;
	virtual bool CopyTextureFromDepthStencilSurface(Texture *param_1) = 0;
	virtual bool CopyTextureFromRenderTarget(Texture *param_1, Texture *param_2) = 0;
	virtual bool CopyTextureFromTexture(Texture *param_1, Texture *param_2) = 0;
	virtual bool CreateDepthStencilSurface(Texture *param_1, int param_2, int param_3, int param_4, int &param_5, int &param_6) = 0;
	virtual bool CreateRenderTarget(Texture *param_1, int param_2, int param_3, int param_4, int &param_5, int &param_6) = 0;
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

struct DeviceConfig_t
{
	DeviceConfig_t() : m_MultiSampleType(0), m_IsVSyn(false), m_pUserData(0) {}
	unsigned int m_BackBufferFormat;
	unsigned int m_DepthStencilFormat;
	unsigned int m_BackBufferWidth;
	unsigned int m_BackBufferHeight;
	int m_MultiSampleType;
	struct HWND__* m_hWnd;
	bool m_IsFullScreen;
	bool m_IsVSyn;
	void* m_pUserData;
};

Magic::RenderCore::VideoDevice* CreateVideoDevice();
void DeleteVideoDevice(Magic::RenderCore::VideoDevice* param_1);
Magic::RenderCore::RenderDevice* CreateRenderDevice(Magic::RenderCore::VideoDevice* param_1, DeviceConfig_t* param_2);
void DeleteRenderDevice(Magic::RenderCore::RenderDevice* param_1);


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

// PLACEHOLDER: UNKNOWN_NORMAL_COPY_MACRO: the quad functions copy a normal as three integers, the strip and triangle functions as one struct.
#define UNKNOWN_NORMAL_COPY_MACRO(out, in) \
	((int *)(out))[0] = ((int *)(in))[0]; \
	((int *)(out))[1] = ((int *)(in))[1]; \
	((int *)(out))[2] = ((int *)(in))[2]

struct sStChunkHeader
{
	unsigned int field_0x0;
	int field_0x4;
	int field_0x8;
	unsigned short field_0xc;
	unsigned short field_0xe;
};

struct sStChunkPVMH
{
	unsigned int field_0x0;
	int field_0x4;
	unsigned short field_0x8;
	unsigned short field_0xa;
};

class TSTChunk
{
public:
	TSTChunk(void *param_1);
	~TSTChunk();
	struct sStChunkHeader *Get();
private:
	struct sStChunkHeader *field_0x0;
	struct sStChunkHeader *field_0x4;
};

struct FUN_004295a0_0
{
	float field_0x0;
	float field_0x4;
	float field_0x8;
	float field_0xc;
	unsigned long field_0x10;
	float field_0x14;
	float field_0x18;
};

struct FUN_0042bdc0_0
{
	struct NJS_POINT3 field_0x0;
	unsigned long field_0xc;
};

struct FUN_0042c090_0
{
	struct NJS_POINT3 field_0x0;
	unsigned long field_0xc;
	float field_0x10;
	float field_0x14;
};

struct FUN_0042cef0_0
{
	struct NJS_POINT3 field_0x0;
	struct NJS_POINT3 field_0xc;
	unsigned long field_0x18;
};

struct FUN_0042d250_0
{
	struct NJS_POINT3 field_0x0;
	struct NJS_POINT3 field_0xc;
	unsigned long field_0x18;
	float field_0x1c;
	float field_0x20;
};

struct FUN_0042bfa0_0
{
	Sint16 field_0x0[4];
};

struct FUN_0042c730_0
{
	unsigned long field_0x0[4];
};

struct FUN_004350b0_1
{
	struct FUN_004350b0_1 *field_0x0;
	struct FUN_004350b0_1 *field_0x4;
	struct NJS_MESHSET *field_0x8;
};

struct FUN_004350b0_2
{
	struct NJS_MESHSET *field_0x0;
	struct FUN_004350b0_1 *field_0x4;
	int field_0x8;
	Magic::RenderCore::VertexBuffer *field_0xc;
	int field_0x10;
	int field_0x14;
	int field_0x18;
	int field_0x1c;
	int field_0x20;
	int field_0x24;
};
