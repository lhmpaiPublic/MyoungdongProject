#include "stdAfx.h"
#include "MainGdiDlg.h"
#include "../Explorer/\ExplorerDlg.h"
#include "../CouponPop/CouponPopDlg.h"
#include "../CouponPop/CompletPopDlg.h"

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
#define NOTICURL	_T("http://smartaq.com/")

TCHAR filename[3][10] = {"ad1.avi", "ad2.avi","ad3.avi"};

CString file;
#define GET_HINSTANCE(hWnd)    ((HINSTANCE)::GetWindowLong((hWnd), GWL_HINSTANCE)) 

//NDEF 통신 데이터 정의
static CString sendcommand[] =	   {"00DC04000FD208046171636F75706F6E4435324C","00DC04000FD208046171636F75706F6E44353243",
									"00DC04000FD208046171636F75706F6E44353241","00DC04000FD208046171636F75706F6E44353350",
									"00DC04000FD208046171636F75706F6E44353352","00DC04000FD208046171636F75706F6E44353248",
"00DC04005FD2104C746578742F61712D4163746976654144424547494E3A415141440D0A41444F52473A47616C617879204E6F74650D0A4C494E4B3A736D6173756E670D0A44454C49564552593A50726F647563742041640D0A454E443A415141440D0A",
"00DC040060D2104D746578742F61712D4163746976654144424547494E3A415141440D0A41444F52473A4D657263656465732042656E7A20434C530D0A4C494E4B3A42656E7A0D0A44454C49564552593A4272616E642041640D0A454E443A415141440D0A",
"00DC04005DD2104A746578742F61712D4163746976654144424547494E3A415141440D0A41444F52473A426C75652053616C740D0A4C494E4B3A41512043696E656D610D0A44454C49564552593A4D6F7669652041640D0A454E443A415141440D0A"
};
#define COUPON_COMMANDNUM1	0
#define COUPON_COMMANDNUM2	1
#define COUPON_COMMANDNUM3	2
#define COUPON_COMMANDNUM4	3
#define COUPON_COMMANDNUM5	4
#define COUPON_COMMANDNUM6	5
#define COUPON_COMMANDNUM7	0
#define COUPON_COMMANDNUM8	1
#define COUPON_COMMANDNUM9	2
#define COUPON_COMMANDNUM10	3
#define COUPON_COMMANDNUM11	4
#define COUPON_COMMANDNUM12	5
#define ADVERT_COMMANDNUM1	6
#define ADVERT_COMMANDNUM2	7
#define ADVERT_COMMANDNUM3	8
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
debug(NULL),
obj(NULL),
hWnd(NULL),
pBrowser(NULL),
filenum(0),
//dualicard(NULL),
bCardConnection(FALSE),
NFCCommandNum(ADVERT_COMMANDNUM1),
bCouponClick(FALSE),
coupondlg(NULL),
aniFlag(0),
aniTime(0)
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

	//|=============================================
	//|듀얼아이 카드 클래스 해제
	//|==================================================
// 	if(dualicard)
// 	{
// 		dualicard->Release();
// 		delete dualicard;	dualicard=NULL;
// 	}

	couponbtn1.DestroyWindow();
	couponbtn2.DestroyWindow();
	couponbtn3.DestroyWindow();
	couponbtn4.DestroyWindow();
	couponbtn5.DestroyWindow();
	couponbtn6.DestroyWindow();
	couponbtn7.DestroyWindow();
	couponbtn8.DestroyWindow();
	couponbtn9.DestroyWindow();
	couponbtn10.DestroyWindow();
	couponbtn11.DestroyWindow();
	couponbtn12.DestroyWindow();

	mpw.DestroyWindow();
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
	//========================================
	// 디버그 출력 클래스
	//========================================
	debug=obj->GetOutputObject();

	//동영상 플레이
	TCHAR CurrentName[MAX_PATH];
	GetModuleFileName(0,CurrentName,sizeof(CurrentName));
	FilePath = CurrentName;
	//
	HRESULT hr = ::CoCreateInstance(WMPLib::CLSID_WindowsMediaPlayer, NULL, CLSCTX_ALL, WMPLib::IID_IWMPPlayer4, (LPVOID*)&pWMP);
	if (SUCCEEDED(hr)) {
		pWMP->put_uiMode(L"none");
		pWMP->get_controls(&pCtrl);
		pWMP->put_enableContextMenu(FALSE);
		pWMP->put_stretchToFit(TRUE);
		pWMP->put_fullScreen(TRUE);
		AtlAxAttachControl(pWMP, mpw.m_hWnd, NULL);
		//		BSTR url(L"mms://liveongame.gscdn.com/L1");
		file = ChangeExt(FilePath, filename[0]);

		pWMP->put_URL(file.AllocSysString());
		pWMP->get_settings(&pSetting);
		pSetting->put_volume(70);
	}
	//
// 	dualicard = new CDualiCardMg();
// 	dualicard->initInterfaceObject(_obj);

	//
	coupondlg = new CCouponPopDlg();

	AqDevice.initDevice(hWnd, obj);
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

// 	byte apdu[MAX_PATH];
// 	int apdulen = MAX_PATH;
// 	CouponRecord::makeApduData("D52A", apdu, apdulen);
	CRect parentRect;
	GetWindowRect(_hWnd, &parentRect);

	CGdiPlusBitmapResource pBitmap1;
 	pBitmap1.Load(IDB_CPPNG01,"PNG");
 	CBitmap bit1 = pBitmap1.GetWinBitmap();
	BITMAP bitmap;
	::GetObject(bit1, sizeof(BITMAP), &bitmap); 
	int imgX = bitmap.bmWidth/3;
	int imgY = bitmap.bmHeight;
	couponbtn1.Create(hWnd, CRect(parentRect.left, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_1);
	couponbtn1.initSuperButton(bit1);
	//couponbtn1.initRgnSuperButton(IDB_CPPNG01, IDB_BTNMASK_1);

	CGdiPlusBitmapResource pBitmap2;
	pBitmap2.Load(IDB_CPPNG02,"PNG");
	CBitmap bit2 = pBitmap2.GetWinBitmap();
	couponbtn2.Create(hWnd, CRect(imgX, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_2);
	couponbtn2.initSuperButton(bit2);

	CGdiPlusBitmapResource pBitmap3;
	pBitmap3.Load(IDB_CPPNG03,"PNG");
	CBitmap bit3 = pBitmap3.GetWinBitmap();
	couponbtn3.Create(hWnd, CRect(imgX*2, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_3);
	couponbtn3.initSuperButton(bit3);

	CGdiPlusBitmapResource pBitmap4;
	pBitmap4.Load(IDB_CPPNG04,"PNG");
	CBitmap bit4 = pBitmap4.GetWinBitmap();
	couponbtn4.Create(hWnd, CRect(parentRect.left, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_4);
	couponbtn4.initSuperButton(bit4);

	CGdiPlusBitmapResource pBitmap5;
	pBitmap5.Load(IDB_CPPNG05,"PNG");
	CBitmap bit5 = pBitmap5.GetWinBitmap();
	couponbtn5.Create(hWnd, CRect(imgX, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_5);
	couponbtn5.initSuperButton(bit5);

	CGdiPlusBitmapResource pBitmap6;
	pBitmap6.Load(IDB_CPPNG06,"PNG");
	CBitmap bit6 = pBitmap6.GetWinBitmap();
	couponbtn6.Create(hWnd, CRect(imgX*2, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_6);
	couponbtn6.initSuperButton(bit6);

	CGdiPlusBitmapResource pBitmap7;
	pBitmap7.Load(IDB_CPPNG07,"PNG");
	CBitmap bit7 = pBitmap7.GetWinBitmap();
	couponbtn7.Create(hWnd, CRect(parentRect.left, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_7);
	couponbtn7.initSuperButton(bit7);
	couponbtn7.ShowWindow(SW_HIDE);

	CGdiPlusBitmapResource pBitmap8;
	pBitmap8.Load(IDB_CPPNG08,"PNG");
	CBitmap bit8 = pBitmap8.GetWinBitmap();
	couponbtn8.Create(hWnd, CRect(imgX, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_8);
	couponbtn8.initSuperButton(bit8);
	couponbtn8.ShowWindow(SW_HIDE);

	CGdiPlusBitmapResource pBitmap9;
	pBitmap9.Load(IDB_CPPNG09,"PNG");
	CBitmap bit9 = pBitmap9.GetWinBitmap();
	couponbtn9.Create(hWnd, CRect(imgX*2, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_9);
	couponbtn9.initSuperButton(bit9);
	couponbtn9.ShowWindow(SW_HIDE);

	CGdiPlusBitmapResource pBitmap10;
	pBitmap10.Load(IDB_CPPNG10,"PNG");
	CBitmap bit10 = pBitmap10.GetWinBitmap();
	couponbtn10.Create(hWnd, CRect(parentRect.left, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_10);
	couponbtn10.initSuperButton(bit10);
	couponbtn10.ShowWindow(SW_HIDE);

	CGdiPlusBitmapResource pBitmap11;
	pBitmap11.Load(IDB_CPPNG11,"PNG");
	CBitmap bit11 = pBitmap11.GetWinBitmap();
	couponbtn11.Create(hWnd, CRect(imgX, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_11);
	couponbtn11.initSuperButton(bit11);
	couponbtn11.ShowWindow(SW_HIDE);

	CGdiPlusBitmapResource pBitmap12;
	pBitmap12.Load(IDB_CPPNG12,"PNG");
	CBitmap bit12 = pBitmap12.GetWinBitmap();
	couponbtn12.Create(hWnd, CRect(imgX*2, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_12);
	couponbtn12.initSuperButton(bit12);
	couponbtn12.ShowWindow(SW_HIDE);

	//미디어 플레이어
	mpw.Create(hWnd, CRect(0, 0, parentRect.right, 826),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);


	pBrowser = new CWTLIExplorer();//(this->m_hWnd);
	if(pBrowser!=NULL)
	{
		if (::IsWindow(pBrowser->Create(_hWnd, CRect(parentRect.left,826+530+10, parentRect.right,parentRect.bottom), _T("about:blank"), WS_CHILD|WS_VISIBLE|WS_BORDER|WS_HSCROLL|WS_VSCROLL)))
		{
			CComVariant vNull;
			CComVariant vUrl(NOTICURL);
			(*pBrowser)->Navigate2(&vUrl, &vNull, &vNull, &vNull, &vNull);
		}
	}
	//HRSRC		hSource = NULL;
	//hSource = FindResource(_Module.GetModuleInstance(), MAKEINTRESOURCE(IDR_GIF2), "GIF");
	//if(hSource){
	//	hSource;
	//}
}
CString   CMainGdiDlg::ChangeExt(CString sPathName, CString sNewExt, char find)
{
	int            nPos;
	CString         sResult;
	nPos= sPathName.ReverseFind(find);
	if(nPos==-1)                        // .을 찾을 수 없다..
		sResult = sPathName +find+sNewExt;
	else
		sResult = sPathName.Left(nPos)+find+sNewExt;
	return sResult;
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
//|버튼 애니메이션
//|
//---------------------------------------------------------------
void CMainGdiDlg::buttonAnimation()
{
	aniTime++;
	if(++aniTime>10)
	{
		if(aniFlag==0)
		{
			couponbtn1.ShowWindow(SW_HIDE);
			couponbtn2.ShowWindow(SW_HIDE);
			couponbtn3.ShowWindow(SW_HIDE);
			couponbtn4.ShowWindow(SW_HIDE);
			couponbtn5.ShowWindow(SW_HIDE);
			couponbtn6.ShowWindow(SW_HIDE);

			couponbtn7.ShowWindow(SW_SHOW);
			couponbtn8.ShowWindow(SW_SHOW);
			couponbtn9.ShowWindow(SW_SHOW);
			couponbtn10.ShowWindow(SW_SHOW);
			couponbtn11.ShowWindow(SW_SHOW);
			couponbtn12.ShowWindow(SW_SHOW);
		}
		else
		{
			//::AnimateWindow(couponbtn1.m_hWnd,1000,AW_ACTIVATE);
			couponbtn1.ShowWindow(SW_SHOW);
			couponbtn2.ShowWindow(SW_SHOW);
			couponbtn3.ShowWindow(SW_SHOW);
			couponbtn4.ShowWindow(SW_SHOW);
			couponbtn5.ShowWindow(SW_SHOW);
			couponbtn6.ShowWindow(SW_SHOW);

			couponbtn7.ShowWindow(SW_HIDE);
			couponbtn8.ShowWindow(SW_HIDE);
			couponbtn9.ShowWindow(SW_HIDE);
			couponbtn10.ShowWindow(SW_HIDE);
			couponbtn11.ShowWindow(SW_HIDE);
			couponbtn12.ShowWindow(SW_HIDE);
		}
		aniTime=0;
		++aniFlag%=2;
	}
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
	case IDC_COUPONBUT_1:
		{
// 			char *buffer = (char*)malloc(32);
// 			memset(buffer, NULL, 32 * sizeof(char));
// 
// 			byte first, second;
// 
// 			buffer[0] = 0x02;
// 			buffer[1] = 0x00;
// 			buffer[2] = 0x01;
// 			buffer[3] = 0x01;
// 
// 			ComputeCrc(&buffer[1], 3, &first, &second);
// 			buffer[4] = first;
// 			buffer[5] = second;
// 			
// 			int sendsize = nfcserial.SendData(buffer, 6);
// 			CString str;
// 			str.Format(_T("%d"),sendsize);
// 			debug->Write(str.GetBuffer(0));
// 
// 			delete(buffer);
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			
			coupondlg->init(IDR_GIF01);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;
		}break;
	case IDC_COUPONBUT_2:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM2;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF02);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;

		}break;
	case IDC_COUPONBUT_3:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM3;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF03);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;
			
		}break;
	case IDC_COUPONBUT_4:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM4;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF04);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;
				
		}break;
	case IDC_COUPONBUT_5:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM5;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF05);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;
					
		}break;
	case IDC_COUPONBUT_6:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM6;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF06);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;					
		}break;
	case IDC_COUPONBUT_7:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM7;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF07);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;

		}break;
	case IDC_COUPONBUT_8:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM8;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF08);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;

		}break;
	case IDC_COUPONBUT_9:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM9;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF09);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;

		}break;
	case IDC_COUPONBUT_10:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM10;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF10);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;					
		}break;
	case IDC_COUPONBUT_11:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM11;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF11);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;

		}break;
	case IDC_COUPONBUT_12:
		{
			bCouponClick=TRUE;
			NFCCommandNum = COUPON_COMMANDNUM12;
			AqDevice.SetNFCCommandNum(NFCCommandNum);

			coupondlg->init(IDR_GIF12);
			coupondlg->DoModal(hWnd);
			bCouponClick=FALSE;
			NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
			AqDevice.SetNFCCommandNum(NFCCommandNum);
			b=TRUE;

		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

BOOL CMainGdiDlg::MediaPlayTimer(UINT_PTR nIDEvent)
{
	BOOL b=FALSE;
	switch(nIDEvent)
	{
	case MAINCLOSE_DELAYTIME:
		{
			b=true;
			WMPLib::WMPPlayState state;
			pWMP->get_playState(&state);
			if(state==WMPLib::wmppsStopped)
			{
				filenum++;
				filenum%=3;
				file = ChangeExt(FilePath, filename[filenum]);
				pWMP->put_URL(file.AllocSysString());
			}
			else if(state==WMPLib::wmppsPlaying)
			{
				//debug->Write(_T("playing"));
				if(bCouponClick==FALSE)
				{
					NFCCommandNum = filenum+ADVERT_COMMANDNUM1;
					AqDevice.SetNFCCommandNum(NFCCommandNum);
				}
			}
 		}
		break;
	}
	buttonAnimation();
	return b;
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
//| UI 조정 이벤트 받기 위한 함수
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::NfcAqDeviceMessage(WPARAM wParam)
{
	BOOL b=FALSE;
	switch (wParam)
	{
	case AQDCMSG_COMPLET:
		{
			if(bCouponClick=TRUE)
			{
				coupondlg->DlgClose(); bCouponClick=FALSE;
			}
			CCompletPopDlg comdlg;
			comdlg.init(IDB_COMPLET);
			comdlg.DoModal(hWnd);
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
//| 
//|
//---------------------------------------------------------------
//00 DC 04 00 0F D2 08 04 61 71 63 6F 75 70 6F 6E 44 35 32 41
// BOOL CMainGdiDlg::CardFindConnectLoop(DWORD* conectflag)
// {
// 	BOOL b=FALSE;
// 	if(!bCardConnection&&dualicard->FindCard())
// 	{
// 		debug->Write(_T("findding"));
// 		//카드 인식을 한번만하도록
// 		CString scardRecv="";
// 		b = dualicard->ApduCommand("00A404000BD4100000004151436F0001",scardRecv);
// 		if(b)
// 		{
// 			bCardConnection=TRUE;
// 			debug->Write(_T("detect"));
// 			b = dualicard->ApduCommand(sendcommand[NFCCommandNum],scardRecv);
// 			if(b)
// 			{
// 				debug->Write(_T("senddata"));
// 
// 				if(bCouponClick=TRUE)
// 				{
// 					coupondlg->DlgClose(); bCouponClick=FALSE;
// 				}
// 				CCompletPopDlg comdlg;
// 				comdlg.init(IDB_COMPLET);
// 				comdlg.DoModal(hWnd);
// 			}
// 		}
// 	}
// 	else if(bCardConnection)
// 	{
// 		CString scardRecv="";
// 		b = dualicard->ApduCommand("00A404000BD4100000004151436F0001",scardRecv);
// 		if(b==FALSE)
// 		{
// 			bCardConnection=FALSE;
// 			debug->Write(_T("detect release"));
// 		}
// 	}
// 	return b;
// }