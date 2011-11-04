//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "CompletPopDlg.h"

void CCompletPopDlg::init(UINT id)
{
	imgid=id;
}
LRESULT CCompletPopDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CGdiPlusBitmapResource pBitmapx;
	pBitmapx.Load(imgid,"PNG");
	CBitmap bitx = pBitmapx.GetWinBitmap();
	BITMAP bitmapx;
	::GetObject(bitx, sizeof(BITMAP), &bitmapx); 
	int imghalfX = bitmapx.bmWidth/2;
	int imghalfY = bitmapx.bmHeight/2;

	m_image.Create(m_hWnd, CRect(0, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COMPLET);
	m_image.initSuperStatic(HBITMAP(bitx));

	_GARgn::ImageLoadRgn(_Module.GetResourceInstance(),IDB_DLGMASK_1 ,"PNG",m_hRgn);
	SetWindowRgn(m_hRgn, true);

	int XCenter=(1080/2)-imghalfX;
	int YCenter=(826+(530/2))-imghalfY;
	SetWindowPos(HWND_TOPMOST, CRect(XCenter, YCenter, XCenter+bitmapx.bmWidth, YCenter+bitmapx.bmHeight), 0);

	//사운드
	GASound::SoundPlay(_T("TaDa.WAV"));
	//투명도 설정
	//SetWindowLong( GWL_EXSTYLE, GetWindowLong( GWL_EXSTYLE) | WS_EX_LAYERED);
	//SetLayeredWindowAttributes(m_hWnd,RGB(255,0,0), 255, LWA_ALPHA|LWA_COLORKEY);
	//종료 타이머
	SetTimer(0,3000,NULL);
	return TRUE;
}
LRESULT CCompletPopDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	if(m_hRgn)
	{
		m_hRgn.DeleteObject();
	}
	m_Timer.StopTimer();
	m_image.DestroyWindow();
	EndDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CCompletPopDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CCompletPopDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
// 	RECT rc;
// 	GetClientRect(&rc);
// 	if(rc.top+100>point.y)
// 		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CCompletPopDlg::OnTimer(UINT_PTR nIDEvent)
{
	PostMessage(WM_CLOSE); KillTimer(0);
}
