
// shRunnerDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "shRunner.h"
#include "shRunnerDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CshRunnerDlg 대화 상자



CshRunnerDlg::CshRunnerDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SHRUNNER_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CshRunnerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, m_ctrDebug);
	DDX_Control(pDX, IDC_DEBUG_CHECK, m_ctrDebugMode);
	DDX_Control(pDX, IDC_EDIT2, m_ctrVar);
	DDX_Control(pDX, IDC_CHECK3, m_ctrStep);
	DDX_Control(pDX, IDC_EDIT3, m_ctrSource);	
}

BEGIN_MESSAGE_MAP(CshRunnerDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
ON_BN_CLICKED(IDRUN, &CshRunnerDlg::OnClickedIdRun)
ON_EN_CHANGE(IDC_EDIT1, &CshRunnerDlg::OnEnChangeEdit1)
//ON_WM_KEYDOWN()
ON_BN_CLICKED(IDC_DEBUG_CHECK, &CshRunnerDlg::OnBnClickedDebugCheck)
ON_EN_CHANGE(IDC_EDIT2, &CshRunnerDlg::OnEnChangeEdit2)
ON_BN_CLICKED(IDC_CHECK3, &CshRunnerDlg::OnClickedCheck3)
ON_BN_CLICKED(IDC_OPEN_FILE, &CshRunnerDlg::OnClickedOpenFile)
ON_BN_CLICKED(IDC_RUN, &CshRunnerDlg::OnClickedRun)
ON_EN_CHANGE(IDC_EDIT3, &CshRunnerDlg::OnEnChangeEdit3)
ON_EN_CHANGE(IDC_RESULT_EDIT, &CshRunnerDlg::OnEnChangeResultEdit)
END_MESSAGE_MAP()


// CshRunnerDlg 메시지 처리기

BOOL CshRunnerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.	
	par.pParent = this;

	CString f;
	CStringW temp = GetCommandLineW();
	AfxExtractSubString(f, temp, 1, ' ');

	StrCpyW(fname, f);

	//StrCpyW(fname, L"D:\\lsh02002");

	CFile fi;
	if (0 == fi.Open(fname, CFile::modeRead | CFile::typeUnicode))
		return TRUE;

	long len = fi.GetLength();

	memset(par.wholeCont, 0, 5000000);
	fi.Read(par.wholeCont, len);
	fi.Close();

	CString source = par.wholeCont;

	m_ctrSource.SetWindowText(source);
	m_ctrSource.UpdateWindow();

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CshRunnerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CshRunnerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CPaintDC dc(this);
		CString scr = par.screen;
		scr.Replace(L"\\n", L"\r\n");
		scr.Replace(L"\\t", L"\t");
		scr.Replace(L"\"", L"");
		
		dc.SetBkMode(TRANSPARENT);
		dc.DrawText(scr, CRect(25, 50, 700, 1000), DT_LEFT | DT_VCENTER | DT_EXPANDTABS);
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CshRunnerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CshRunnerDlg::OnClickedIdRun()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.			
}


void CshRunnerDlg::OnEnChangeEdit1()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

BOOL CshRunnerDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CDialog::PreTranslateMessage(pMsg);
}


void CshRunnerDlg::OnBnClickedDebugCheck()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	BOOL bChecked = m_ctrDebugMode.GetCheck();

	if (bChecked == TRUE)
	{
		par.isDebugMode = TRUE;
	}
	else
	{
		par.isDebugMode = FALSE;
	}
}


void CshRunnerDlg::OnEnChangeEdit2()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CshRunnerDlg::OnClickedCheck3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	BOOL bChecked = m_ctrStep.GetCheck();

	if (bChecked == TRUE)
	{
		par.isStep = TRUE;
	}
	else
	{
		par.isStep = FALSE;
	}
}

void CshRunnerDlg::OnCbnSelchangeCombo1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int i = m_ctrCombo.GetCurSel();
	CString data;
	m_ctrCombo.GetLBText(i, data);

	par.speed = wcstod(data.GetString(), NULL);

	UpdateData(FALSE);
}


void CshRunnerDlg::OnClickedOpenFile()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	static TCHAR BASED_CODE szFilter[] = _T("모든파일(*.*)|*.*||");
	CFileDialog dlg(TRUE, _T("*"), _T("interFile"), OFN_HIDEREADONLY, szFilter);

	if (IDOK == dlg.DoModal())
	{
		CString pathName = dlg.GetPathName();

		CFile fi;
		if (0 == fi.Open(pathName, CFile::modeRead | CFile::typeUnicode))
			return;		

		memset(par.wholeCont, 0, 5000000);
		fi.Read(par.wholeCont, fi.GetLength());
		fi.Close();

		//CString source = par.wholeCont;

		m_ctrSource.SetWindowText(par.wholeCont);
		m_ctrSource.UpdateWindow();
	}
}


void CshRunnerDlg::OnClickedRun()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.	
	if (StrCmpW(par.wholeCont, L"") == 0)
		return;

	par.screen = L"";

	par.tableEmpty();
	par.LoadProgram();

	par.insertLCVarStackTable();
	StrCpyW(par.stackHead->next->currFuncName, L"global");
	par.RunPreGlobal();

	par.deleteRecentLCVarStackTable();
	Invalidate(TRUE);

	par.structInfo.PrintChild();
/*
	shClassDeclInfo* cdInfo = par.vcClassDeclHead->next;
	CString data;

	CString aaa;

	while (cdInfo != par.vcClassDeclTail)
	{	
		LetConstVarCont*ss=cdInfo->head->next;

		data += cdInfo->structVarName + L" :=> \r\n( ";

		while (ss != cdInfo->tail)
		{
			aaa.Format(L"\ %s\r\n", ss->name);
			data += aaa;
			ss = ss->next;
		}

		data += L"\r\n)\r\n";

		cdInfo = cdInfo->next;
	}

	AfxMessageBox(data);
*/
}

void CshRunnerDlg::OnEnChangeEdit3()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CshRunnerDlg::OnEnChangeResultEdit()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
