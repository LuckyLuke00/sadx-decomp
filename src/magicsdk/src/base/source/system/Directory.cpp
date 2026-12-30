#include "decls.h"
#include "../../../../../advertise.h"
#include <windows.h>
#include <string.h>

namespace Magic
{
namespace Base
{
void FileTimeToSystemTime(FILETIME* pFileTime, SystemTime_t* pSystemTime);
}
}

// FUNCTION: SADX 0x00929800
void Magic::Base::FileTimeToSystemTime(FILETIME* pFileTime, SystemTime_t* pSystemTime)
{
	FILETIME LocalFileTime;
	SYSTEMTIME LocalSysTime;
	if (pFileTime != 0 && pSystemTime != 0)
	{
		::FileTimeToLocalFileTime(pFileTime, &LocalFileTime);
		::FileTimeToSystemTime(&LocalFileTime, &LocalSysTime);
		pSystemTime->m_Year = LocalSysTime.wYear;
		pSystemTime->m_Month = LocalSysTime.wMonth;
		pSystemTime->m_DayOfWeek = LocalSysTime.wDayOfWeek;
		pSystemTime->m_Day = LocalSysTime.wDay;
		pSystemTime->m_Hour = LocalSysTime.wHour;
		pSystemTime->m_Minute = LocalSysTime.wMinute;
		pSystemTime->m_Second = LocalSysTime.wSecond;
		pSystemTime->m_Milliseconds = LocalSysTime.wMilliseconds;
	}
}

// FUNCTION: SADX 0x00929870
bool Magic::Base::Directory::Create(const std::string& param_1)
{
	if (!param_1.empty())
	{
		return CreateDirectoryA(param_1.c_str(), 0) != 0;
	}
	return false;
}

// FUNCTION: SADX 0x009298a0
int Magic::Base::Directory::GetSpecifiedFileAttributes(const std::string& param_1)
{
	if (param_1.empty())
	{
		return -1;
	}
	int var1 = 0;
	DWORD var2 = GetFileAttributesA(param_1.c_str());
	if (var2 == 0xffffffff)
	{
		return var2;
	}
	if ((var2 & FILE_ATTRIBUTE_ARCHIVE) != 0)
	{
		var1 |= 1;
	}
	if ((var2 & FILE_ATTRIBUTE_DIRECTORY) != 0)
	{
		var1 |= 2;
	}
	if ((var2 & FILE_ATTRIBUTE_HIDDEN) != 0)
	{
		var1 |= 4;
	}
	if ((var2 & FILE_ATTRIBUTE_NORMAL) != 0)
	{
		var1 |= 8;
	}
	if ((var2 & FILE_ATTRIBUTE_READONLY) != 0)
	{
		var1 |= 0x10;
	}
	return var1;
}

// FUNCTION: SADX 0x00929900
void Magic::Base::Directory::SetCurrentWorkingDirectory(const std::string& param_1)
{
	if (!param_1.empty())
	{
		SetCurrentDirectoryA(param_1.c_str());
	}
}

// FUNCTION: SADX 0x00929920
Magic::Base::FileTree_t::Dir_t::Dir_t()
{
	m_pSubFileTree = 0;
}

// DIFF: code: the game calls the loop that destroys the file entries directly, and our link keeps vector::_Destroy around it.
// FUNCTION: SADX 0x00929940
Magic::Base::FileTree_t::~FileTree_t()
{
	FUN_00407240(m_DirList);
}

// FUNCTION: SADX 0x009299d0
std::string Magic::Base::Directory::GetCurrentModuleDirectory()
{
	char local_10c[MAX_PATH];
	GetModuleFileNameA(0, local_10c, MAX_PATH);
	*strrchr(local_10c, '\\') = '\0';
	return local_10c;
}

// DIFF: code: the game takes the result's address on the stack, so an ordinary object called this function. No caller is left in the exe.
// FUNCTION: SADX 0x00929a50
std::string Magic::Base::Directory::GetCurrentWorkingDirectory()
{
	char local_10c[MAX_PATH];
	GetCurrentDirectoryA(MAX_PATH, local_10c);
	return local_10c;
}

// FUNCTION: SADX 0x00929ab0
Magic::Base::FileTree_t::Dir_t::~Dir_t()
{
	delete m_pSubFileTree;
}

// FUNCTION: SADX 0x00929b20
void Magic::Base::Directory::GetFileTree(const std::string& path, FileTree_t* pFileTree)
{
	WIN32_FIND_DATAA wfd;
	std::string curr = Path::NormalizeSlash(path + "\\*.*", '\\');
	HANDLE var1 = FindFirstFileA(curr.c_str(), &wfd);
	if (var1 == INVALID_HANDLE_VALUE)
	{
		return;
	}
	for (BOOL var3 = TRUE; var3; var3 = FindNextFileA(var1, &wfd))
	{
		if (strcmp(wfd.cFileName, "..") != 0 && strcmp(wfd.cFileName, ".") != 0)
		{
			if (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
			{
				curr = Path::NormalizeSlash(path + "\\" + wfd.cFileName, '\\');
				FileTree_t::Dir_t* dir = new FileTree_t::Dir_t();
				dir->m_DirName = curr;
				FileTree_t* var2 = new FileTree_t();
				GetFileTree(curr, var2);
				dir->m_pSubFileTree = var2;
				pFileTree->m_DirList.push_back(dir);
			}
			else
			{
				FileTree_t::FileInfo_t fileInfo;
				fileInfo.m_Name = std::string(wfd.cFileName);
				FileTimeToSystemTime(&wfd.ftCreationTime, &fileInfo.m_CreationTime);
				FileTimeToSystemTime(&wfd.ftLastAccessTime, &fileInfo.m_LastAccessTime);
				FileTimeToSystemTime(&wfd.ftLastWriteTime, &fileInfo.m_LastWriteTime);
				pFileTree->m_FileInfoList.push_back(fileInfo);
			}
		}
	}
	FindClose(var1);
}
