#include "stdAfx.h"

//생성자
CAQCmdFormat::CAQCmdFormat(void)
{

}
//소멸자
CAQCmdFormat::~CAQCmdFormat(void)
{

}

//STX
const byte CAQCmdFormat::stx_aqformat = 0x02;

//Command Value
const byte CAQCmdFormat::NfcOpen = 0x10;
const byte CAQCmdFormat::NfcClose = 0x11;
const byte CAQCmdFormat::PollingLoopStart = 0x12;
const byte CAQCmdFormat::PollingLoopStop = 0x13;
const byte CAQCmdFormat::SetParameter = 0x14;
const byte CAQCmdFormat::GetParameter = 0x15;
const byte CAQCmdFormat::NdefDataWrite = 0x20;
const byte CAQCmdFormat::NdefDataRead = 0x21;
const byte CAQCmdFormat::NfcApduCmdResp = 0x22;
const byte CAQCmdFormat::Iso7816Open = 0x40;
const byte CAQCmdFormat::Iso7816Close = 0x41;
const byte CAQCmdFormat::Iso7816ApduCmdResp = 0x42;
const byte CAQCmdFormat::EventData = 0x80;
const byte CAQCmdFormat::ReadReaderVersion = 0x99;

//Response Value
const byte CAQCmdFormat::Ok = 0x00;
const byte CAQCmdFormat::CrcError = 0x01;
const byte CAQCmdFormat::UnknownCommand = 0x02;
const byte CAQCmdFormat::Timeout = 0x03;

//폴링 스타트 Data
//Reader Mode Setting
const byte CAQCmdFormat::Reader_None = 0x00;
const byte CAQCmdFormat::Reader_TypeA = 0x01;
const byte CAQCmdFormat::Reader_TypeB = 0x02;
const byte CAQCmdFormat::Reader_Felica212 = 0x04;
const byte CAQCmdFormat::Reader_Felica424 = 0x08;
const byte CAQCmdFormat::Reader_Iso15693 = 0x10;

//P2P Mode Setting
const byte CAQCmdFormat::P2P_None = 0x00;
const byte CAQCmdFormat::P2P_106Kpassive = 0x01;
const byte CAQCmdFormat::P2P_212Kpassive = 0x02;
const byte CAQCmdFormat::P2P_424Kpassive = 0x04;
const byte CAQCmdFormat::P2P_106Kactive = 0x08;
const byte CAQCmdFormat::P2P_212Kactive = 0x10;
const byte CAQCmdFormat::P2P_424Kactive = 0x20;

//Card Emulation Mode Setting
const byte CAQCmdFormat::Card_None = 0x00;
const byte CAQCmdFormat::Card_Hostcard = 0x01;
const byte CAQCmdFormat::Card_Swpcard = 0x02;
const byte CAQCmdFormat::Card_Wicard = 0x04;

//Set Parameter
//Reader Mode
const byte CAQCmdFormat::ReaderParameter_base = 0x01;
//P2P Mode
const byte CAQCmdFormat::P2PParameter_base = 0x02;
//Card Mode
const byte CAQCmdFormat::CardParameter_base = 0x04;

//NDEF Data Write
//Card Mode에 사용할 Tag Type 4의 NDEF 데이터를 Write한다

//Event Data
//Reader Mode
const byte CAQCmdFormat::ReaderEvent_base = 0x01;
const byte CAQCmdFormat::ReaderEvent_TargetDiscovered[2] = {0x01, 0x10};
const byte CAQCmdFormat::ReaderEvent_TargetEventResp[2] = {0x01, 0x11};
//P2P Mode
const byte CAQCmdFormat::P2PEvent_base = 0x02;
//Card Mode
const byte CAQCmdFormat::CardEvent_base = 0x03;
const byte CAQCmdFormat::CardEvent_FieldOn[2] = {0x03, 0x11};
const byte CAQCmdFormat::CardEvent_CardDeactivated[2] = {0x03, 0x12};
const byte CAQCmdFormat::CardEvent_CardActivated[2] = {0x03, 0x13};
const byte CAQCmdFormat::CardEvent_FieldOff[2] = {0x03, 0x14};

unsigned short CAQCmdFormat::UpdateCrc(unsigned char ch, unsigned short* lpwCrc)
{
	ch = (ch^(unsigned char)((*lpwCrc)&0x00FF));
	ch = (ch^(ch<<4));
	*lpwCrc = (*lpwCrc>>8)^((unsigned short)ch<<8)^((unsigned short)ch<<3)^((unsigned short)ch>>4);
	return(*lpwCrc);
}
void CAQCmdFormat::ComputeCrc(char* Data, int Length, byte* TransmitFirst, byte* TransmitSecond)
{
	unsigned char chBlock;
	unsigned short wCrc;
	wCrc = 0xFFFF; //ISO/IEC 13239(formetly ISO/IEC 3309)
	do{
		chBlock = *Data++;
		UpdateCrc(chBlock, &wCrc);
	}while(--Length);
	wCrc = ~wCrc; //ISO/IEC 13239(formetly ISO/IEC 3309)
	*TransmitFirst = (byte)(wCrc&0xFF);
	*TransmitSecond = (byte)((wCrc>>8)&0xFF);
}
//Command Data
byte* CAQCmdFormat::makeCommandData(byte stx, byte cmd, byte* data, int datalen, byte* CommandData, int& CommandDatalen)
{
	memset(CommandData, NULL, CommandDatalen);
	short len = (1+datalen)&0xFFFF;
	CommandData[0]=stx;
	CommandData[3]=cmd;
	if(len<=CommandDatalen)
	{
		memcpy(&CommandData[1], &len, 2);
		memcpy(&CommandData[4], &data[0], datalen);
		CommandDatalen=len;
		return (CommandData);
	}
	return NULL;
}
//Response Data
byte CAQCmdFormat::RespCommandData(byte* data, int datalen, byte* RespCommandData, int& RespCommandDatalen, byte& RespCommand)
{
	memset(RespCommandData, NULL, RespCommandDatalen);
	memcpy(&RespCommandDatalen, &data[1], 2);
	RespCommandDatalen-=2;
	memcpy(&RespCommandData[0], &data[5], RespCommandDatalen);
	RespCommand=data[3];
	return data[4];
}

