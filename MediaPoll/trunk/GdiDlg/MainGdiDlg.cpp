#include "stdAfx.h"
#include "MainGdiDlg.h"
#include "../Explorer/\ExplorerDlg.h"

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
debug(NULL),
obj(NULL),
hWnd(NULL),
pBrowser(NULL)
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
	GetClientRect(_hWnd, &parentRect);

	CGdiPlusBitmapResource pBitmap;
 	pBitmap.Load(IDB_PNG5,"PNG");
 	CBitmap bit = pBitmap.GetWinBitmap();
	BITMAP bitmap;
	::GetObject(bit, sizeof(BITMAP), &bitmap);  
	couponbtn1.Create(hWnd, CRect(parentRect.left, parentRect.bottom/3, 0, 0),_T("아웃백 3000원"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTONTEST);
	couponbtn1.initSuperButton(bit);

	CGdiPlusBitmapResource pBitmap1;
	pBitmap1.Load(IDB_PNG5,"PNG");
	CBitmap bit1 = pBitmap1.GetWinBitmap();
	couponbtn2.Create(hWnd, CRect(parentRect.left, parentRect.bottom/3+bitmap.bmHeight, 0, 0),_T("아웃백 3000원"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTONTEST);
	couponbtn2.initSuperButton(bit1);

 	CGdiPlusBitmapResource pBitmap2;
 	pBitmap2.Load(IDB_PNG5,"PNG");
	CBitmap bit2 = pBitmap2.GetWinBitmap();
 	couponbtn3.Create(hWnd, CRect(parentRect.right/3, parentRect.bottom/3, 0, 0),_T("아웃백 3000원"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTONTEST);
 	couponbtn3.initSuperButton(bit2);

	CGdiPlusBitmapResource pBitmap3;
	pBitmap3.Load(IDB_PNG5,"PNG");
	CBitmap bit3 = pBitmap3.GetWinBitmap();
	couponbtn4.Create(hWnd, CRect(parentRect.right/3, parentRect.bottom/3+bitmap.bmHeight, 0, 0),_T("아웃백 3000원"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTONTEST);
	couponbtn4.initSuperButton(bit3);

	CGdiPlusBitmapResource pBitmap4;
	pBitmap4.Load(IDB_PNG5,"PNG");
	CBitmap bit4 = pBitmap4.GetWinBitmap();
	couponbtn5.Create(hWnd, CRect(parentRect.right-(parentRect.right/3), parentRect.bottom/3, 0, 0),_T("아웃백 3000원"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTONTEST);
	couponbtn5.initSuperButton(bit4);

	CGdiPlusBitmapResource pBitmap5;
	pBitmap5.Load(IDB_PNG5,"PNG");
	CBitmap bit5 = pBitmap5.GetWinBitmap();
	couponbtn6.Create(hWnd, CRect(parentRect.right-(parentRect.right/3), parentRect.bottom/3+bitmap.bmHeight, 0, 0),_T("아웃백 3000원"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTONTEST);
	couponbtn6.initSuperButton(bit5);


	//미디어 플레이어
	mpw.Create(hWnd, CRect(0, 0, parentRect.right, parentRect.bottom/3),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);


	pBrowser = new CWTLIExplorer();//(this->m_hWnd);
	if(pBrowser!=NULL)
	{
		if (::IsWindow(pBrowser->Create(_hWnd, CRect(parentRect.left,parentRect.bottom-(parentRect.bottom/3), parentRect.right,parentRect.bottom), _T("about:blank"), WS_CHILD|WS_VISIBLE|WS_BORDER|WS_HSCROLL|WS_VSCROLL)))
		{
			CComVariant vNull;
			CComVariant vUrl(NOTICURL);
			(*pBrowser)->Navigate2(&vUrl, &vNull, &vNull, &vNull, &vNull);
		}
	}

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
		BSTR url(L"E:\\_VCProject\\MyoungdongProject\\MediaPoll\\trunk\\11.avi");
		pWMP->put_URL(url);
		pWMP->get_settings(&pSetting);
		pSetting->put_volume(100);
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
	case IDC_SUPERBUTTONTEST:
		{
			BSTR url(L"E:\\_VCProject\\MyoungdongProject\\MediaPoll\\trunk\\team04chr01homerun04.avi");
			pWMP->put_URL(url);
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