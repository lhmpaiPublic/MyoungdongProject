//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CouponDlg.h"
CCouponDlg::CCouponDlg():
aniFlag(0),
aniTime(0),
bDestoryFlag(FALSE),
moveindex(0)
{

}
void CCouponDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}

LRESULT CCouponDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	NfcThread.Create(ThreadProcess, (LPVOID)this);
	RespEvent.Create();

	CGdiPlusBitmapResource pBitmap1;
	pBitmap1.Load(IDB_CPPNG01,"PNG");
	CBitmap bit1 = pBitmap1.GetWinBitmap();
	BITMAP bitmap;
	::GetObject(bit1, sizeof(BITMAP), &bitmap); 
	int imgX = bitmap.bmWidth/3;
	int imgY = bitmap.bmHeight;

	couponbtn1.Create(m_hWnd, CRect(0, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_1);
	couponbtn1.initSuperButton(HBITMAP(bit1));
	//couponbtn1.initRgnSuperButton(IDB_CPPNG01, IDB_BTNMASK_1);

	couponbtn2.Create(m_hWnd, CRect(imgX, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_2);
	couponbtn2.initSuperButton(IDB_CPPNG02);

	couponbtn3.Create(m_hWnd, CRect(imgX*2, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_3);
	couponbtn3.initSuperButton(IDB_CPPNG03);

	couponbtn4.Create(m_hWnd, CRect(0, imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_4);
	couponbtn4.initSuperButton(IDB_CPPNG04);

	couponbtn5.Create(m_hWnd, CRect(imgX, imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_5);
	couponbtn5.initSuperButton(IDB_CPPNG05);

	couponbtn6.Create(m_hWnd, CRect(imgX*2, imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_6);
	couponbtn6.initSuperButton(IDB_CPPNG06);


	couponbtn7.Create(m_hWnd, CRect(0, imgY*2, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_7);
	couponbtn7.initSuperButton(IDB_CPPNG07);
	//couponbtn7.ShowWindow(SW_HIDE);

	couponbtn8.Create(m_hWnd, CRect(imgX, imgY*2, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_8);
	couponbtn8.initSuperButton(IDB_CPPNG08);
	//couponbtn8.ShowWindow(SW_HIDE);

	couponbtn9.Create(m_hWnd, CRect(imgX*2, imgY*2, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_9);
	couponbtn9.initSuperButton(IDB_CPPNG09);
	//couponbtn9.ShowWindow(SW_HIDE);

	couponbtn10.Create(m_hWnd, CRect(0, imgY*3, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_10);
	couponbtn10.initSuperButton(IDB_CPPNG10);
	//couponbtn10.ShowWindow(SW_HIDE);

	couponbtn11.Create(m_hWnd, CRect(imgX, imgY*3, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_11);
	couponbtn11.initSuperButton(IDB_CPPNG11);
	//couponbtn11.ShowWindow(SW_HIDE);

	couponbtn12.Create(m_hWnd, CRect(imgX*2, imgY*3, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_COUPONBUT_12);
	couponbtn12.initSuperButton(IDB_CPPNG12);
	//couponbtn12.ShowWindow(SW_HIDE);

	move1.push_back(&couponbtn1);
	move1.push_back(&couponbtn4);
	move1.push_back(&couponbtn7);
	move1.push_back(&couponbtn10);

	move2.push_back(&couponbtn2);
	move2.push_back(&couponbtn5);
	move2.push_back(&couponbtn8);
	move2.push_back(&couponbtn11);

	move3.push_back(&couponbtn3);
	move3.push_back(&couponbtn6);
	move3.push_back(&couponbtn9);
	move3.push_back(&couponbtn12);
	//투명도 설정
	//SetWindowLong( GWL_EXSTYLE, GetWindowLong( GWL_EXSTYLE) | WS_EX_LAYERED);
	SetWindowPos(NULL, CRect(0, 826, imgX*3, 826+(imgY*2)), 0);
	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CCouponDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);

	bDestoryFlag=TRUE;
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

	return 0;
}
LRESULT CCouponDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CCouponDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CCouponDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CCouponDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_COUPONCLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
void CCouponDlg::buttonAnimation()
{
	if(++aniTime>60)
	{
		static int  xMove = 0;
		static int  yMove = 0;
		yMove+=18;
		BOOL anistop;
// 		anistop = couponbtn1.MoveAnimation(yMove)&0x01;
// 		anistop = couponbtn4.MoveAnimation(yMove)&0x01;
// 		anistop = couponbtn7.MoveAnimation(yMove)&0x01;
// 		anistop = couponbtn10.MoveAnimation(yMove)&0x01;
// 
// 		anistop = couponbtn2.MoveAnimation(yMove)&0x01;
// 		anistop = couponbtn5.MoveAnimation(yMove)&0x01;
// 		anistop = couponbtn8.MoveAnimation(yMove)&0x01;
// 		anistop = couponbtn11.MoveAnimation(yMove)&0x01;
// 
// 		anistop = couponbtn3.MoveAnimation(yMove)&0x01;
// 		anistop = couponbtn6.MoveAnimation(yMove)&0x01;
// 		anistop = couponbtn9.MoveAnimation(yMove)&0x01;
// 		anistop = couponbtn12.MoveAnimation(yMove)&0x01;
		for(int i = 0; i < 4; i++)
		{
			anistop =  move1[(i+moveindex)%4]->MoveAnimation(yMove)&0x01;
			anistop =  move2[(i+moveindex)%4]->MoveAnimation(yMove)&0x01;
			anistop =  move3[(i+moveindex)%4]->MoveAnimation(yMove)&0x01;
		}
		
		if(anistop)
		{
			yMove=0; aniTime=0;
			couponbtn1.SetChangePos();
			couponbtn2.SetChangePos();
			couponbtn3.SetChangePos();
			couponbtn4.SetChangePos();
			couponbtn5.SetChangePos();
			couponbtn6.SetChangePos();
			couponbtn7.SetChangePos();
			couponbtn8.SetChangePos();
			couponbtn9.SetChangePos();
			couponbtn10.SetChangePos();
			couponbtn11.SetChangePos();
			couponbtn12.SetChangePos();
			++moveindex%=4;
		}

	}
}

//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CCouponDlg::ThreadProcess(LPVOID lpArg)
{
	CCouponDlg *CouponDlg = (CCouponDlg *)lpArg;
	while (CouponDlg->NfcThread.IsRunning()  && CouponDlg->NfcThread.WaitForThread(COUPONDLGTHREAD_LOOPTIME)==FALSE)
	{
		CouponDlg->buttonAnimation();
	}
	return 0;
}