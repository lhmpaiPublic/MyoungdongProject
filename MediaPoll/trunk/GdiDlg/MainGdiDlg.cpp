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
timenum(0),
filenum(0)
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
	m_Timer.StopTimer();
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
	couponbtn2.Create(hWnd, CRect(parentRect.left, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_2);
	couponbtn2.initSuperButton(bit1);

 	CGdiPlusBitmapResource pBitmap2;
 	pBitmap2.Load(IDB_CPPNG3,"PNG");
	CBitmap bit2 = pBitmap2.GetWinBitmap();
 	couponbtn3.Create(hWnd, CRect(imgX, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_3);
 	couponbtn3.initSuperButton(bit2);

	CGdiPlusBitmapResource pBitmap3;
	pBitmap3.Load(IDB_CPPNG4,"PNG");
	CBitmap bit3 = pBitmap3.GetWinBitmap();
	couponbtn4.Create(hWnd, CRect(imgX, 826+imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_4);
	couponbtn4.initSuperButton(bit3);

	CGdiPlusBitmapResource pBitmap4;
	pBitmap4.Load(IDB_CPPNG5,"PNG");
	CBitmap bit4 = pBitmap4.GetWinBitmap();
	couponbtn5.Create(hWnd, CRect(imgX*2, 826, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_5);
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

	m_Timer.SetTimerOwner(this); 
	if(!m_Timer.SetInterval(20000)) 
	{ 
		return; 
	} 
	m_Timer.SetCount(-1); 
	m_Timer.StartTimer(); 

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
//|
//|
//---------------------------------------------------------------
void CMainGdiDlg::OnMMTimer(UINT uID)
{
	if(filenum==1){
		if(timenum>2)
		{
			filenum=0; timenum=0;
			file = ChangeExt(FilePath, filename[filenum]);
			pWMP->put_URL(file.AllocSysString());
		}
		timenum++;
	}else{
		filenum=1;timenum=0;
		file = ChangeExt(FilePath, filename[filenum]);
		pWMP->put_URL(file.AllocSysString());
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
	case IDC_COUPONBUT_1:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNG1);
			dlg.DoModal();
			b=TRUE;
		}break;
	case IDC_COUPONBUT_2:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNG2);
			dlg.DoModal();
			b=TRUE;

		}break;
	case IDC_COUPONBUT_3:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNG3);
			dlg.DoModal();
			b=TRUE;
			
		}break;
	case IDC_COUPONBUT_4:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNG4);
			dlg.DoModal();
			b=TRUE;
				
		}break;
	case IDC_COUPONBUT_5:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNG5);
			dlg.DoModal();
			b=TRUE;
					
		}break;
	case IDC_COUPONBUT_6:
		{
			CCouponPopDlg dlg;
			dlg.init(IDB_CPPNG6);
			dlg.DoModal();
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
// 			if(filenum==1){
// 				if(timenum>2)
// 				{
// 					filenum=0; timenum=0;
// 					file = ChangeExt(FilePath, filename[filenum]);
// 					pWMP->put_URL(file.AllocSysString());
// 				}
// 				timenum++;
// 			}else{
// 				filenum=1;timenum=0;
// 				file = ChangeExt(FilePath, filename[filenum]);
// 				pWMP->put_URL(file.AllocSysString());
// 			}
		}
		break;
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