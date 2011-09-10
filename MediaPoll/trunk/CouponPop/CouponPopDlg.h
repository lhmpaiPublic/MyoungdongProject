// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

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
	//======================================================//
	//			
	//======================================================//
	CMultiMediaTimer<CCouponPopDlg> m_Timer;
	UINT imgid;
// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)

	void init(UINT id)
	{
		imgid=id;
	}
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
	{
		CGdiPlusBitmapResource pBitmapx;
		pBitmapx.Load(IDB_CPPNGX,"PNG");
		CBitmap bitx = pBitmapx.GetWinBitmap();
		BITMAP bitmapx;
		::GetObject(bitx, sizeof(BITMAP), &bitmapx); 
		int imgbtnX = bitmapx.bmWidth/3;
		int imgbtnY = bitmapx.bmHeight;
		int Xbtnpos = 1080-50;
		int Ybtnpos = 10; 
		couponbtnx.Create(m_hWnd, CRect(Xbtnpos, Ybtnpos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_X);
		couponbtnx.initSuperButton(bitx);

		//CenterWindow(GetParent());
		CGdiPlusBitmapResource pBitmap;
		pBitmap.Load(imgid,"PNG");
		CBitmap bit = pBitmap.GetWinBitmap();
		BITMAP bitmap;
		::GetObject(bit, sizeof(BITMAP), &bitmap); 
		int imgX = bitmap.bmWidth;
		int imgY = bitmap.bmHeight;
		int Xcenter = 0;
		int Ycenter = 826;
 		couponpopimg.Create(this->m_hWnd, CRect(0, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);
 		couponpopimg.initSuperStatic(pBitmap.GetWinBitmap());
		SetWindowPos(NULL, CRect(Xcenter, Ycenter, Xcenter+imgX, Ycenter+imgY), 0);

		//종료 타이머
		m_Timer.SetTimerOwner(this); 
		if(!m_Timer.SetInterval(5000)) 
		{ 
			return TRUE; 
		} 
		m_Timer.SetCount(1); 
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
		PostMessage(WM_CLOSE);
	}
	LRESULT OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	{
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
