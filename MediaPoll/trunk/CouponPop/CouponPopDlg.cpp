//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CouponPopDlg.h"

void CCouponPopDlg::init(UINT id)
{
	//
	bClose=FALSE;
	gifid=id;
}
void CCouponPopDlg::DlgClose()
{
	if(bClose==FALSE)
		PostMessage(WM_CLOSE);
	bClose=TRUE;
}
LRESULT CCouponPopDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{

	// 		CSize size = m_image->GetSize();
	// 
	// 		int Xcenter = 0;
	// 		int Ycenter = 826;
	//  		couponpopimg.Create(this->m_hWnd, CRect(0, 0, size.cx, size.cy),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);
	// 		m_image->InitAnimation(couponpopimg.m_hWnd, CPoint(0,0));
	// 		SetWindowPos(NULL, CRect(Xcenter, Ycenter, Xcenter+size.cx, Ycenter+size.cy), 0);

	int Xcenter = 0;
	int Ycenter = 826;
	if (m_hWnd)
	{
		m_wndBanner.SubclassWindow(m_hWnd);
		if (m_wndBanner.Load(MAKEINTRESOURCE(gifid),_T("GIF")))
			m_wndBanner.Draw();
	};
	SetWindowPos(NULL, CRect(Xcenter, Ycenter, 0, 0), SWP_NOSIZE);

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
void CCouponPopDlg::OnMMTimer(UINT uID)
{
	if(bClose==FALSE)
		PostMessage(WM_CLOSE);
	bClose=TRUE;
}
LRESULT CCouponPopDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// GDI+
	//		delete m_image;
	//		couponbtnx.DestroyWindow();
	//		couponpopimg.DestroyWindow();
	EndDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CCouponPopDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CCouponPopDlg::OnMouseMove(UINT nFlags, CPoint point)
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
void CCouponPopDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch(nID)
	{
	case IDC_COUPONBUT_X:
		{
			PostMessage(WM_CLOSE);
		}
	}
}
