
#include "stdAfx.h"

//--------------------------------------------------------------
//|
//|버튼 멤버 함수
//|
//---------------------------------------------------------------

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAtlmapNfcData::CAtlmapNfcData(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAtlmapNfcData::~CAtlmapNfcData(void)
{
	DeleteDataAll();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlmapNfcData::AddData(int name, byte* data, int datalen)
{
	BOOL b=FALSE;
	if(storage.Lookup(name)==NULL)
	{
		Data dt;
		dt.datalen=datalen;
		dt.data = new byte[datalen];
		memcpy(dt.data, data, datalen);
		storage[name]=dt;
		b=TRUE;
	}

	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlmapNfcData::DeleteData(int name)
{
	if(storage.IsEmpty()) return FALSE;
	BOOL b=FALSE;
	NfcCommandPair bitpair = NULL;
	if(bitpair = storage.Lookup(name))
	{
		delete bitpair->m_value.data;
		//메모리 해제
		storage.RemoveKey(name);
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlmapNfcData::DeleteDataAll()
{
	if(storage.IsEmpty()) return FALSE;
	POSITION pos = storage.GetStartPosition();
	while (pos)
	{
		NfcCommandPair bitpair = NULL;
		bitpair = storage.GetNext(pos);
		delete bitpair->m_value.data;
	}
	//리스트에서 모두 삭제
	storage.RemoveAll();
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
int CAtlmapNfcData::GetData(int name, byte* data, int datalen)
{
	if(storage.IsEmpty()) return NULL;
	Data dt;
	if(storage.Lookup(name, dt))
	{
		datalen = dt.datalen;
		memcpy(data, dt.data, datalen);
		return datalen;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
int CAtlmapNfcData::GetNdefData(int name, byte* data, int datalen)
{
	if(storage.IsEmpty()) return NULL;
	Data dt;
	if(storage.Lookup(name, dt))
	{
		datalen = dt.datalen-5;
		memcpy(data, &dt.data[5], datalen);
		return datalen;
	}
	return 0;
}
