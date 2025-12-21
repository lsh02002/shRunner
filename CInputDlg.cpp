// CInputDlg.cpp: 구현 파일
//

#include "pch.h"
#include "shRunner.h"
#include "afxdialogex.h"
#include "CInputDlg.h"


// CInputDlg 대화 상자

IMPLEMENT_DYNAMIC(CInputDlg, CDialogEx)

CInputDlg::CInputDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_INPUT, pParent)
	, m_strNumber(_T(""))
	, m_strQuery(_T(""))
{

}

CInputDlg::~CInputDlg()
{

}

void CInputDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_INPUT_EDIT, m_strNumber);
	DDX_Text(pDX, IDC_QUERY, m_strQuery);
}


BEGIN_MESSAGE_MAP(CInputDlg, CDialogEx)
	ON_EN_CHANGE(IDC_INPUT_EDIT, &CInputDlg::OnEnChangeInputEdit)
	ON_STN_CLICKED(IDC_QUERY, &CInputDlg::OnStnClickedQuery)
END_MESSAGE_MAP()


// CInputDlg 메시지 처리기


void CInputDlg::OnEnChangeInputEdit()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CInputDlg::OnStnClickedQuery()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

