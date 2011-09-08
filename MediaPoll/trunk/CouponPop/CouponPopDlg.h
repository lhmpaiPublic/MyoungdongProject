// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CCouponPopDlg : public CDialogImpl<CCouponPopDlg>
{
public:
	enum { IDD = IDD_COUPONPOP };

	BEGIN_MSG_MAP(CAboutDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		COMMAND_ID_HANDLER(IDCANCEL, OnCloseCmd)
	END_MSG_MAP()

	CSuperButton couponpopbtn;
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
		//CenterWindow(GetParent());
		CGdiPlusBitmapResource pBitmap;
		pBitmap.Load(imgid,"PNG");
		CBitmap bit = pBitmap.GetWinBitmap();
		BITMAP bitmap;
		::GetObject(bit, sizeof(BITMAP), &bitmap); 
		int imgX = bitmap.bmWidth/3;
		int imgY = bitmap.bmHeight;

		int Xcenter = (1080/2) - (imgX/2); //화면 넓이 절반 - 이미지 절반
		int Ycenter = 826 + 10; //쿠폰 위치 + 10
		couponpopbtn.Create(this->m_hWnd, CRect(0, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONPOPBUT_1);
		couponpopbtn.initSuperButton(pBitmap.GetWinBitmap());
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
		couponpopbtn.DestroyWindow();
		EndDialog(wID);
		return 0;
	}
};
