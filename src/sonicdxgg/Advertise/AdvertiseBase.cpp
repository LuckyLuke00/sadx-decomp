#include "decls.h"

class TObject
{
	const char *ClassName;
	unsigned short Signal;
	unsigned short Tag;
	class TObject *Prev;
	class TObject *Next;
	class TObject *Parent;
	class TObject *Child;

public:
	virtual ~TObject();
};

class TAdvertiseBase : public TObject
{
	struct AdvertiseBaseParam
	{
		struct NJS_TEXLIST *TexList;
		long TexNumber;
		struct NJS_POINT2 Top;
		struct NJS_POINT2 Size;
		float Priority;
		unsigned long Color;
		struct NJS_POINT2 UvTop;
		struct NJS_POINT2 UvDown;
	};
	struct AdvertiseBaseParam Param;

public:
	void SetTexlist(struct NJS_TEXLIST *param_1);
	void SetColor(unsigned long param_1);
};

// FUNCTION: SADX 0x00907da0
void TAdvertiseBase::SetTexlist(struct NJS_TEXLIST *param_1)
{
	Param.TexList = param_1;
}

// FUNCTION: SADX 0x00908040
void TAdvertiseBase::SetColor(unsigned long param_1)
{
	Param.Color = param_1;
}
