#include "stdAfx.h"

#define COUPONMAXLEN_MAKEPAYLOAD 256
//--------------------------------------------------------------
//|
//|//생성자
//|
//---------------------------------------------------------------
CouponRecord::CouponRecord(void)
{

}

//--------------------------------------------------------------
//|
//|//소멸자
//|
//---------------------------------------------------------------
CouponRecord::~CouponRecord(void)
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Header D2
const byte CouponRecord::NfcCoupon_Header=0xD2;
//Type Length
const byte CouponRecord::NfcCoupon_TypeLength=0x0D;
//Payload Length
const byte CouponRecord::NfcCoupon_PayloadLength=0x04;
//Payload Type aqcoupon
const byte CouponRecord::NfcCoupon_PayloadType[13]={0x74, 0x65, 0x78, 0x74, 0x2F, 0x61, 0x71, 0x63, 0x6F, 0x75, 0x70, 0x6F, 0x6E};
//Apud header
const byte CouponRecord::NfcCoupon_Apdu[4]={0x00, 0xDC, 0x04, 0x00};

//--------------------------------------------------------------
//|
//| Payload 만들기
//|
//---------------------------------------------------------------
byte* CouponRecord::makePayloadData(CString key, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	NfcParserData[NfcParserDatalen++]=NfcCoupon_Header;
	NfcParserData[NfcParserDatalen++]=NfcCoupon_TypeLength;
	NfcParserData[NfcParserDatalen++]=NfcCoupon_PayloadLength;
	memcpy(&NfcParserData[NfcParserDatalen], NfcCoupon_PayloadType, NfcCoupon_TypeLength);
	NfcParserDatalen+=NfcCoupon_TypeLength;
	memcpy(&NfcParserData[NfcParserDatalen], key.GetBuffer(), key.GetLength());
	NfcParserDatalen += key.GetLength();
	return NfcParserData;
}
//--------------------------------------------------------------
//|
//| APDU
//|
//---------------------------------------------------------------
byte* CouponRecord::makeApduData(CString key, byte* ApduData, int& ApudDatalen)
{
	byte payload[COUPONMAXLEN_MAKEPAYLOAD];
	int payloadlen=COUPONMAXLEN_MAKEPAYLOAD;
	makePayloadData(key, &payload[0], payloadlen);
	//배열 초기화
	memset(ApduData, NULL, ApudDatalen);
	ApudDatalen=0;
	memcpy(&ApduData[ApudDatalen], &NfcCoupon_Apdu[0], 4);
	ApudDatalen+=4;
	ApduData[ApudDatalen++]=payloadlen&0xFF;
	memcpy(&ApduData[ApudDatalen], &payload[0], payloadlen);
	ApudDatalen+=payloadlen;
	return ApduData;
}