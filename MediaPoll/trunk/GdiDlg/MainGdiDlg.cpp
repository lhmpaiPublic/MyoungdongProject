#include "stdAfx.h"
#include "MainGdiDlg.h"
#include "../Explorer/\ExplorerDlg.h"
#include "../CouponPop/CouponPopDlg.h"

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
dualicard(NULL),
bCardConnection(FALSE)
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
	//컴포트 닫기
	nfcserial.Close();

	couponbtn1.DestroyWindow();
	couponbtn2.DestroyWindow();
	couponbtn3.DestroyWindow();
	couponbtn4.DestroyWindow();
	couponbtn5.DestroyWindow();
	couponbtn6.DestroyWindow();

	mpw.DestroyWindow();
}
//--------------------------------------------------------------
//|
//|선언된 객체를 생성한다
//|
//---------------------------------------------------------------
CString file;
#define GET_HINSTANCE(hWnd)    ((HINSTANCE)::GetWindowLong((hWnd), GWL_HINSTANCE)) 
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
}
//--------------------------------------------------------------
//|
//|dlg 초기화 
//|
//---------------------------------------------------------------
#define ad_herry _T("http://imgnews.naver.net/image/057/2011/08/10/20110810202939_10_0_1094138_12_4_18.jpg")

#define NOTICURL	_T("http://www.imyq.co.kr")

TCHAR filename[3][10] = {"ad1.avi", "ad2.avi","ad3.avi"};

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

	CRect parentRect;
	GetWindowRect(_hWnd, &parentRect);

	CGdiPlusBitmapResource pBitmap;
 	pBitmap.Load(IDB_CPPNG1,"PNG");
 	CBitmap bit = pBitmap.GetWinBitmap();
	BITMAP bitmap;
	::GetObject(bit, sizeof(BITMAP), &bitmap); 
	int imgX = bitmap.bmWidth/3;
	int imgY = bitmap.bmHeight;
	couponbtn1.Create(hWnd, CRect(parentRect.left, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_1);
	couponbtn1.initSuperButton(bit);

	CGdiPlusBitmapResource pBitmap1;
	pBitmap1.Load(IDB_CPPNG2,"PNG");
	CBitmap bit1 = pBitmap1.GetWinBitmap();
	couponbtn2.Create(hWnd, CRect(imgX, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_2);
	couponbtn2.initSuperButton(bit1);

	CGdiPlusBitmapResource pBitmap2;
	pBitmap2.Load(IDB_CPPNG3,"PNG");
	CBitmap bit2 = pBitmap2.GetWinBitmap();
	couponbtn3.Create(hWnd, CRect(imgX*2, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_3);
	couponbtn3.initSuperButton(bit2);

	CGdiPlusBitmapResource pBitmap3;
	pBitmap3.Load(IDB_CPPNG4,"PNG");
	CBitmap bit3 = pBitmap3.GetWinBitmap();
	couponbtn4.Create(hWnd, CRect(parentRect.left, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_4);
	couponbtn4.initSuperButton(bit3);

	CGdiPlusBitmapResource pBitmap4;
	pBitmap4.Load(IDB_CPPNG5,"PNG");
	CBitmap bit4 = pBitmap4.GetWinBitmap();
	couponbtn5.Create(hWnd, CRect(imgX, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_5);
	couponbtn5.initSuperButton(bit4);

	CGdiPlusBitmapResource pBitmap5;
	pBitmap5.Load(IDB_CPPNG6,"PNG");
	CBitmap bit5 = pBitmap5.GetWinBitmap();
	couponbtn6.Create(hWnd, CRect(imgX*2, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_6);
	couponbtn6.initSuperButton(bit5);


	//미디어 플레이어
	mpw.Create(hWnd, CRect(0, 0, parentRect.right, 826),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);


	pBrowser = new CWTLIExplorer();//(this->m_hWnd);
	if(pBrowser!=NULL)
	{
		if (::IsWindow(pBrowser->Create(_hWnd, CRect(parentRect.left,826+530, parentRect.right,parentRect.bottom), _T("about:blank"), WS_CHILD|WS_VISIBLE|WS_BORDER|WS_HSCROLL|WS_VSCROLL)))
		{
			CComVariant vNull;
			CComVariant vUrl(NOTICURL);
			(*pBrowser)->Navigate2(&vUrl, &vNull, &vNull, &vNull, &vNull);
		}
	}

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
		pSetting->put_volume(100);
	}
	//시리얼 통신
	//nfcserial.Open(3);

	//
	dualicard = new CDualiCardMg();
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
//| 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
CString sendd = _T("NFC");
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
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNGBIG1);
			dlg.DoModal(hWnd);
			b=TRUE;
		}break;
	case IDC_COUPONBUT_2:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNGBIG2);
			dlg.DoModal(hWnd);
			b=TRUE;

		}break;
	case IDC_COUPONBUT_3:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNGBIG3);
			dlg.DoModal(hWnd);
			b=TRUE;
			
		}break;
	case IDC_COUPONBUT_4:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNGBIG4);
			dlg.DoModal(hWnd);
			b=TRUE;
				
		}break;
	case IDC_COUPONBUT_5:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNGBIG5);
			dlg.DoModal(hWnd);
			b=TRUE;
					
		}break;
	case IDC_COUPONBUT_6:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNGBIG6);
			dlg.DoModal(hWnd);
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

BOOL CMainGdiDlg::Timer(UINT_PTR nIDEvent)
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
				filenum%=2;
				file = ChangeExt(FilePath, filename[filenum]);
				pWMP->put_URL(file.AllocSysString());
			}
			else if(state==WMPLib::wmppsPlaying)
			{
				debug->Write(_T("playing"));
			}
 		}
		break;
	}
// 	if(nfcserial.IsOpened())
// 	{
// 		debug->Write(_T("serial open"));
// 		TCHAR data[MAX_PATH];
// 		memset(data,NULL,MAX_PATH*sizeof(TCHAR));
// 		int len = nfcserial.ReadData(data, MAX_PATH);
// 		if(len>0)
// 		{
// 			CString str;
// 			str.Format(_T("길이:%d"),len);
// 			debug->Write(str.GetBuffer(0));
// 			CString str2="data:";
// 			str2+=CTypeChangHelp::byteToHexbyteValue(data, len);
// 			debug->Write(str2.GetBuffer(0));
// 		}
// 	}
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

unsigned short CMainGdiDlg::UpdateCrc(unsigned char ch, unsigned short *lpwCrc)
{
	ch = (ch^(unsigned char)((*lpwCrc) & 0x00FF));
	ch = (ch^(ch<<4));
	*lpwCrc = (*lpwCrc >> 8)^((unsigned short)ch << 8)^((unsigned short)ch<<3)^((unsigned short)ch>>4);
	return(*lpwCrc);
}

void CMainGdiDlg::ComputeCrc(char *Data, int Length, BYTE *TransmitFirst, BYTE *TransmitSecond)
{
	unsigned char chBlock;
	unsigned short wCrc;
	wCrc = 0xFFFF; /* ISO/IEC 13239 (formerly ISO/IEC 3309) */
	do {
		chBlock = *Data++;
		UpdateCrc(chBlock, &wCrc);
	} while (--Length);
	wCrc = ~wCrc; /* ISO/IEC 13239 (formerly ISO/IEC 3309) */
	*TransmitFirst = (BYTE) (wCrc & 0xFF);
	*TransmitSecond = (BYTE) ((wCrc >> 8) & 0xFF);
	return;
}

//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::CardFindConnectLoop(DWORD* conectflag)
{
	BOOL b=FALSE;
	if(!bCardConnection&&dualicard->FindCard())
	{
		//카드 인식을 한번만하도록
		CString scardRecv="";
		b = dualicard->ApduCommand("00A404000BD4100000004151436F0001",scardRecv);
		if(b)
		{
			bCardConnection=TRUE;
		}
	}
	else if(bCardConnection)
	{
		CString scardRecv="";
		b = dualicard->ApduCommand("00A404000BD4100000004151436F0001",scardRecv);
		if(b==FALSE)
		{
			bCardConnection=FALSE;
		}
	}
	return b;
}