// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once


LPCWSTR gifname[] = {L"coupongif1.gif", L"coupongif2.gif", L"coupongif3.gif", L"coupongif4.gif", L"coupongif5.gif", L"coupongif6.gif"};
class CCouponPopDlg : public CDialogImpl<CCouponPopDlg>, public CMessageFilter
{
public:
	enum { IDD = IDD_COUPONPOP };

	BEGIN_MSG_MAP(CCouponPopDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		COMMAND_ID_HANDLER(IDCANCEL, OnCloseCmd)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	CSuperButton couponbtnx;
	CSuperStatic couponpopimg;
	// GDI+
	ImageEx*			m_image;
	BOOL bClose;
	//======================================================//
	//			
	//======================================================//
	CMultiMediaTimer<CCouponPopDlg> m_Timer;
// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)

	void init(UINT id)
	{
		m_image = NULL;
		// GDI+
		m_image = new ImageEx(gifname[id]);
		//
		bClose=FALSE;
	}
	void DlgClose()
	{
		if(bClose==FALSE)
			PostMessage(WM_CLOSE);
		bClose=TRUE;
	}
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
	{
		
		CSize size = m_image->GetSize();

		int Xcenter = 0;
		int Ycenter = 826;
 		couponpopimg.Create(this->m_hWnd, CRect(0, 0, size.cx, size.cy),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);
		m_image->InitAnimation(couponpopimg.m_hWnd, CPoint(0,0));
 		//couponpopimg.initSuperStatic(pBitmap.GetWinBitmap());
		SetWindowPos(NULL, CRect(Xcenter, Ycenter, Xcenter+size.cx, Ycenter+size.cy), 0);

// 		CGdiPlusBitmapResource pBitmapx;
// 		pBitmapx.Load(IDB_CPPNGX,"PNG");
// 		CBitmap bitx = pBitmapx.GetWinBitmap();
// 		BITMAP bitmapx;
// 		::GetObject(bitx, sizeof(BITMAP), &bitmapx); 
// 		int imgbtnX = bitmapx.bmWidth/3;
// 		int imgbtnY = bitmapx.bmHeight;
// 		int Xbtnpos = 1080-50;
// 		int Ybtnpos = 10; 
// 		couponbtnx.Create(m_hWnd, CRect(Xbtnpos, Ybtnpos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_X);
// 		couponbtnx.initSuperButton(bitx);
// 		//couponbtnx.SetAlpaColor(RGB(255,255,255));

		//종료 타이머
		m_Timer.SetTimerOwner(this); 
		if(!m_Timer.SetInterval(8000)) 
		{ 
			return TRUE; 
		} 
		m_Timer.SetCount(2); 
		m_Timer.StartTimer(); 
		return TRUE;
	}
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnMMTimer(UINT uID)
	{
		if(bClose==FALSE)
			PostMessage(WM_CLOSE);
		bClose=TRUE;
	}
	LRESULT OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	{
		// GDI+
		delete m_image;
		couponbtnx.DestroyWindow();
		couponpopimg.DestroyWindow();
		EndDialog(wID);
		return 0;
	}
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	BOOL PreTranslateMessage(MSG* pMsg)
	{
		return CWindow::IsDialogMessage(pMsg);
	}
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnMouseMove(UINT nFlags, CPoint point)
	{
		// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
		RECT rc;
		GetClientRect(&rc);
		if(rc.top+100>point.y)
			PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	}
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
	{
		switch(nID)
		{
		case IDC_COUPONBUT_X:
			{
				PostMessage(WM_CLOSE);
			}
		}
	}
};
