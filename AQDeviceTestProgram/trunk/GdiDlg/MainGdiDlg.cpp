#include "stdAfx.h"
#include "MainGdiDlg.h"

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
debug(NULL),
obj(NULL),
hWnd(NULL)
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CMainGdiDlg::~CMainGdiDlg()
{
}
//--------------------------------------------------------------
//|
//|사용중인 객체를 메모리에서 제거한다
//|
//---------------------------------------------------------------
void CMainGdiDlg::ControlDestroy()
{
	CommandListViewEditText.DestroyWindow();
	CommandListViewEdit.DestroyWindow();
	CommandEditText.DestroyWindow();
	CommandEdit.DestroyWindow();
	CommandValueStringEdit.DestroyWindow();
	NfcModeList.DestroyWindow();
	NfcTypeList.DestroyWindow();
	NfcOpenbut.DestroyWindow();
	NfcClosebut.DestroyWindow();
	CmdMakebut.DestroyWindow();
	PollingLoopStartbut.DestroyWindow();
	PollingLoopStopbut.DestroyWindow();
	NfcCommandFuncList.DestroyWindow();
}
//--------------------------------------------------------------
//|
//|선언된 객체를 생성한다
//|
//---------------------------------------------------------------
void CMainGdiDlg::initInterfaceObject(IMyObject* _obj)
{
	//========================================
	// 오브젝트 관리 생성 관리 클래스
	//========================================
	obj=_obj;
}
//--------------------------------------------------------------
//|
//|dlg 초기화 
//|
//---------------------------------------------------------------
void CMainGdiDlg::initDlg(HWND _hWnd)
{
	//========================================
	// HWND 저장
	//========================================
	hWnd = _hWnd;
	//========================================
	// Rgn으로 원을 그린다
	//========================================
	//
	fontinfo.lfHeight   = 21;
	fontinfo.lfWeight   = 0;
	fontinfo.lfEscapement  = 0;
	fontinfo.lfOrientation  = 0;
	fontinfo.lfWeight   = FW_BOLD;
	fontinfo.lfItalic   = FALSE;
	fontinfo.lfUnderline  = FALSE;
	fontinfo.lfStrikeOut  = FALSE;
	fontinfo.lfCharSet   = DEFAULT_CHARSET;
	fontinfo.lfOutPrecision = OUT_DEFAULT_PRECIS;
	fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
	fontinfo.lfQuality   = DEFAULT_QUALITY;
	fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	_tcscpy_s(fontinfo.lfFaceName,sizeof(fontinfo.lfFaceName),_T("굴림체"));
	fontcolor=RGB(255,0,0);

	//Composite Mode Setting
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Composite, CAQCmdFormat::Composite_CardModeDataChange, "CardModeDataChange");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Composite, CAQCmdFormat::Composite_AutoModeChange, "AutoModeChange");	

	//Reader Mode Setting
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_Iso15693, "Reader_Iso15693");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_Felica424, "Reader_Felica424");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_Felica212, "Reader_Felica212");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_TypeB, "Reader_TypeB");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_TypeA, "Reader_TypeA");

	//P2P Mode Setting
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_424Kactive, "P2P_424Kactive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_212Kactive, "P2P_212Kactive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_106Kactive, "P2P_106Kactive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_424Kpassive, "P2P_424Kpassive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_212Kpassive, "P2P_212Kpassive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_106Kpassive, "P2P_106Kpassive");
	
	//Card Emulation Mode Setting
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Card, CAQCmdFormat::Card_Wicard, "Card_Wicard");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Card, CAQCmdFormat::Card_Swpcard, "Card_Swpcard");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Card, CAQCmdFormat::Card_Hostcard, "Card_Hostcard");

	CRect parentRect;
	::GetClientRect(_hWnd, &parentRect);

	//NFC Open
	NfcOpenbut.Create(hWnd, CRect(parentRect.left,parentRect.top+ 5, parentRect.left+120, parentRect.top+40),_T("NFCOpen"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_NFCOPEN);
	//NFC Close
	NfcClosebut.Create(hWnd, CRect(parentRect.left+120,parentRect.top+ 5, parentRect.left+240, parentRect.top+40),_T("NFCClose"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_NFCCLOSE);
	//Command Data Make
	CmdMakebut.Create(hWnd, CRect(parentRect.right-90,parentRect.top+ 40, parentRect.right-10, parentRect.top+80),_T("CmdMake"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_CMDMAKE);

	//Polling Start
	PollingLoopStartbut.Create(hWnd, CRect(parentRect.left+610, parentRect.bottom-270, parentRect.left+710, parentRect.bottom-240),_T("PollingStart"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_POLLINGLOOPSTART);
	//Polling Stop
	PollingLoopStopbut.Create(hWnd, CRect(parentRect.left+720, parentRect.bottom-270, parentRect.left+820, parentRect.bottom-240),_T("PollingStop"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_POLLINGLOOPSTOP);

	//COMMAND Text
	CommandEditText.Create(hWnd, CRect(parentRect.left, parentRect.top+50, parentRect.left+80, parentRect.top+80),_T("COMMAND"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);
	//COMMAND View Text
	CommandListViewEditText.Create(hWnd, CRect(parentRect.left, parentRect.bottom-230, parentRect.left+200, parentRect.bottom-210),_T("COMMAND VIEW"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);

	DWORD dwEditStyle = WS_VISIBLE|WS_CHILD|WS_BORDER|WS_HSCROLL|ES_MULTILINE;;
	//COMMAND
	CommandValueStringEdit.Create(hWnd, CRect(parentRect.left+80, parentRect.top+40, parentRect.right-100, parentRect.top+80), _T(""), dwEditStyle, WS_EX_CLIENTEDGE, IDC_SUPEREDIT_COMMANDAPDUSTRING);
	//Edit Style
	//DWORD dwEditStyle = WS_VISIBLE|WS_CHILD|WS_BORDER|WS_HSCROLL|ES_MULTILINE;;
	//COMMAND
	CommandEdit.Create(hWnd, CRect(parentRect.left, parentRect.top+80, parentRect.right, parentRect.top+125), _T(""), dwEditStyle, WS_EX_CLIENTEDGE, IDC_SUPEREDIT_COMMAND);
	//Edit Style
	DWORD dwEditMultilineStyle = WS_VISIBLE|WS_CHILD|WS_BORDER|WS_VSCROLL|ES_MULTILINE;
	//COMMAND View
	CommandListViewEdit.Create(hWnd, CRect(parentRect.left, parentRect.bottom-200, parentRect.right, parentRect.bottom), _T(""), dwEditMultilineStyle, WS_EX_CLIENTEDGE, IDC_SUPEREDIT_COMMANDVIEW);
	

	//Combo Style
	DWORD dwStyle = WS_VISIBLE|WS_CHILD|WS_BORDER | WS_CLIPCHILDREN | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED;
	NfcModeList.Create(hWnd, CRect(parentRect.left, parentRect.bottom-270, parentRect.left+200, parentRect.bottom-245), _T(""), dwStyle,NULL, IDC_SUPERCOMBO_NFCPOLLINGMODE );
	NfcModeList.SetItemHeight(-1,25);
	NfcModeList.AddString("Composite Mode");
	NfcModeList.AddString("Reader Mode");
	NfcModeList.AddString("P2P Mode");
	NfcModeList.AddString("Card Emulation Mode");
	NfcModeList.SetCurSel(1);

	NfcTypeList.Create(hWnd, CRect(parentRect.left+200, parentRect.bottom-270, parentRect.left+400, parentRect.bottom-245), _T(""), dwStyle,NULL, IDC_SUPERCOMBO_NFCPOLLINGTYPE );
	NfcTypeList.SetItemHeight(-1,25);
	cmdlist.GetCmdNameCombo(CAQCmdFormat::PollingEventType_Reader, &NfcTypeList);
	NfcTypeList.SetCurSel(0);

	NfcCommandFuncList.Create(hWnd, CRect(parentRect.left+400, parentRect.bottom-270, parentRect.left+600, parentRect.bottom-245), _T(""), dwStyle,NULL, IDC_SUPERCOMBO_NFCPOLLINGTYPE );
	NfcCommandFuncList.SetItemHeight(-1,25);
	NfcCommandFuncList.AddString("NdefDataWrite");
	comFunc.AddTail(CAQCmdFormat::NdefDataWrite);
	NfcCommandFuncList.AddString("NdefDataRead");
	comFunc.AddTail(CAQCmdFormat::NdefDataRead);
	NfcCommandFuncList.AddString("NfcApduCmdResp");
	comFunc.AddTail(CAQCmdFormat::NfcApduCmdResp);
	NfcCommandFuncList.AddString("MifareAuth");
	comFunc.AddTail(CAQCmdFormat::MifareAuth);
	NfcCommandFuncList.AddString("MifareRead");
	comFunc.AddTail(CAQCmdFormat::MifareRead);
	NfcCommandFuncList.AddString("MifareWrite");
	comFunc.AddTail(CAQCmdFormat::MifareWrite);
	NfcCommandFuncList.AddString("MifareInc");
	comFunc.AddTail(CAQCmdFormat::MifareInc);
	NfcCommandFuncList.AddString("MifareDec");
	comFunc.AddTail(CAQCmdFormat::MifareDec);
	NfcCommandFuncList.AddString("MifareTranser");
	comFunc.AddTail(CAQCmdFormat::MifareTranser);
	NfcCommandFuncList.AddString("MifareRestore");
	comFunc.AddTail(CAQCmdFormat::MifareRestore);
	NfcCommandFuncList.AddString("NppServer");
	comFunc.AddTail(CAQCmdFormat::NppServer);
	NfcCommandFuncList.AddString("NppClient");
	comFunc.AddTail(CAQCmdFormat::NppClient);
	NfcCommandFuncList.SetCurSel(0);
	if(AqDevice.initDevice(hWnd, obj))
	{
		LoadCommandData();
	}
}
//--------------------------------------------------------------
//|
//|Dlg 그리기 함수
//|
//---------------------------------------------------------------
void CMainGdiDlg::DrawPaint()
{
	CPaintDC dc(hWnd);
}
//--------------------------------------------------------------
//|
//| 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ButtonClickedMessage(UINT uNotifyCode, int nID)
{
	BOOL b=FALSE;
	switch(nID)
	{
	case IDC_SUPERBUTTON_NFCOPEN:
		{
			AqDevice.NFCOpen();
		}break;
	case IDC_SUPERBUTTON_NFCCLOSE:
		{
			AqDevice.NFCClose();
		}break;
	case IDC_SUPERBUTTON_POLLINGLOOPSTART:
		{
			//polling mode value
			int pollingmode = NfcModeList.GetCurSel();
			//polling type value
			byte pollingtype =  NfcTypeList.GetCurSel();
			//type string value
			CString str = (char*)NfcTypeList.GetItemData(pollingtype);
			//polling type 가져오기
			byte _cmd=0;
			cmdlist.GetCmd(pollingmode, str, _cmd);
			//func type
			int functype = comFunc.GetAt(comFunc.FindIndex(NfcCommandFuncList.GetCurSel()));
			AqDevice.PollingStartting(pollingmode, _cmd, functype);

			byte sendbuffer[MAX_COMMANDDATA];
			int intlen;
			switch(functype)
			{
			case AqDevice.NdefDataWrite:
			case AqDevice.NppClient:
				{
					intlen = commanddata.GetNdefData(0, &sendbuffer[0], MAX_COMMANDDATA);
				}
				break;
			case AqDevice.NfcApduCmdResp:
				{
					intlen = commanddata.GetApduCmdData(0, &sendbuffer[0], MAX_COMMANDDATA);
				}
				break;
			}
			AqDevice.SetNFCCommandData(sendbuffer, intlen);
// 			if(functype==AqDevice.NdefDataWrite)
// 				intlen = commanddata.GetNdefData(0, &sendbuffer[0], MAX_COMMANDDATA);
// 			else if(functype==AqDevice.NfcApduCmdResp)
// 				intlen = commanddata.GetData(0, &sendbuffer[0], MAX_COMMANDDATA);
// 			AqDevice.SetNFCCommandData(sendbuffer, intlen);

		}break;
	case IDC_SUPERBUTTON_POLLINGLOOPSTOP:
		{
			AqDevice.PollingStop();
		}break;
	case IDC_SUPERBUTTON_CMDMAKE:
		{
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|강제로 다시 그리기
//|
//---------------------------------------------------------------
void CMainGdiDlg::MainGdiinvalidateRect(CRect* Rc, BOOL bErase)
{
	InvalidateRect(hWnd, Rc, bErase);
	//InvalidateRect를 강제로 바로 실행 하기 위해존제..
	UpdateWindow(hWnd);
}
//--------------------------------------------------------------
//|
//|//User Message
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::UserMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch(uMsg)
	{
	case WM_MAINGDICALL:
		{
			switch(wParam)
			{
			case tagcomplet:
				{
					
				}break;
			default:
				{
					AqDevice.DeviceCmdCallMessage(wParam);
				}break;
			}
		}break;
	case WM_COMMANDDEBUGSTRING:
		{
			char vc_b[BUFFSIZE_1024]; 
			ATOM atom = (ATOM)lParam; 
			GlobalGetAtomName(atom, vc_b, BUFFSIZE_1024); 
			CommandListViewEdit.MultiAddText(vc_b);

		}break;
	default:
		{
		}break;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|//User Message
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ControlNotifyMessage(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch(uNotifyCode)
	{
	case CBN_SELCHANGE:
		{
			switch(nID)
			{
			case IDC_SUPERCOMBO_NFCPOLLINGMODE:
				{
					int cursel = NfcModeList.GetCurSel();
					NfcTypeList.ResetContent();
					cmdlist.GetCmdNameCombo(cursel, &NfcTypeList);
					NfcTypeList.SetCurSel(0);
				}break;
			}

		}break;
	default:
		{
		}break;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|//Data Setting
//|
//---------------------------------------------------------------
void CMainGdiDlg::DataSetting()
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

BOOL CMainGdiDlg::NfcEventCall(WPARAM wParam)
{
	return AqDevice.NfcEventCall(wParam);;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainGdiDlg::LoadCommandData()
{
	byte apdu[MAX_COMMANDDATA];
	int apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000000032", apdu, apdulen);
	int urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(0, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000000044", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(1, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000000055", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(2, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000000022", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(3, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000000004", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(4, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000000052", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(5, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000000034", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(6, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000000035", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(7, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000010001", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(8, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000010002", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(9, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000010003", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(10, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	CouponRecord::makePayloadData("sid=1:bid=00000000000000010004", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://1.234.6.207/a.apk", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(11, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	ContentsMallRecord::makePayloadData("music:http://www.youtube.com/watch?v=9e5UHSc6u0M", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(12, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	ContentsMallRecord::makePayloadData("music:http://www.youtube.com/watch?v=xqe9nXEyG0o", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(13, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	ContentsMallRecord::makePayloadData("mp3:http://121.254.234.134/p/mp3/Disco_Lounge.mp3", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(14, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	ContentsMallRecord::makePayloadData("mp3:http://121.254.234.134/p/mp3/Avant_Jazz.mp3", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(15, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	ContentsMallRecord::makePayloadData("video:롯데리아;http://121.254.234.134/p/lotteria.html", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(16, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	ContentsMallRecord::makePayloadData("video:카페베네;http://121.254.234.134/p/caffebene.html", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(17, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	ContentsMallRecord::makePayloadData("video:베스킨라빈스31;http://121.254.234.134/p/BaskinRobbins.html", apdu, apdulen);
	urilen = MAX_COMMANDDATA-apdulen;
	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
	apdulen+=urilen;
	commanddata.AddData(18, apdu, apdulen);
}