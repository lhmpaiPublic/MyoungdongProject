// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once


class CCompletPopDlg : public CDialogImpl<CCompletPopDlg>, public CMessageFilter
{
public:
	enum { IDD = IDD_COMPLETDLG };

	BEGIN_MSG_MAP(CCompletPopDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		COMMAND_ID_HANDLER(IDCANCEL, OnCloseCmd)
		MSG_WM_TIMER(OnTimer)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	CSuperStatic m_image;
	int imgid;
	//======================================================//
	//			
	//======================================================//
	CMultiMediaTimer<CCompletPopDlg> m_Timer;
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
		pBitmapx.Load(imgid,"PNG");
		CBitmap bitx = pBitmapx.GetWinBitmap();
		BITMAP bitmapx;
		::GetObject(bitx, sizeof(BITMAP), &bitmapx); 
		int imghalfX = bitmapx.bmWidth/2;
		int imghalfY = bitmapx.bmHeight/2;
	
		m_image.Create(m_hWnd, CRect(0, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COMPLET);
		m_image.initSuperStatic(bitx);

		int XCenter=(1080/2)-imghalfX;
		int YCenter=(826+(530/2))-imghalfY;
		SetWindowPos(NULL, CRect(XCenter, YCenter, XCenter+bitmapx.bmWidth, YCenter+bitmapx.bmHeight), 0);

		//사운드
		GASound::SoundPlay(_T("TaDa.WAV"));
		//투명도 설정
		SetWindowLong( GWL_EXSTYLE, GetWindowLong( GWL_EXSTYLE) | WS_EX_LAYERED);
		SetLayeredWindowAttributes(m_hWnd,RGB(255,0,0), 255, LWA_ALPHA|LWA_COLORKEY);
		//종료 타이머
		SetTimer(0,3000,NULL);
		return TRUE;
	}
	LRESULT OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	{
		m_image.DestroyWindow();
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
	void OnTimer(UINT_PTR nIDEvent)
	{
		PostMessage(WM_CLOSE); KillTimer(0);
	}
};
