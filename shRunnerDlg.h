
// shRunnerDlg.h: 헤더 파일
//

#pragma once

#include "shParser.h"

// CshRunnerDlg 대화 상자
class CshRunnerDlg : public CDialogEx
{
// 생성입니다.
public:
	CshRunnerDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SHRUNNER_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

public:
	BOOL once;
	WCHAR fname[100];
	shParser par;
	CEdit m_ctrDebug;
	CButton m_ctrDebugMode;
	CEdit m_ctrVar;
	CEdit m_ctrSource;
	CComboBox m_ctrCombo;
	CButton m_ctrStep;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

	afx_msg void OnClickedIdRun();	
	afx_msg void OnEnChangeEdit1();
//	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedCheck1();	
	afx_msg void OnBnClickedDebugCheck();	
	afx_msg void OnEnChangeEdit2();
	afx_msg void OnClickedCheck3();
	afx_msg void OnCbnSelchangeCombo1();
	afx_msg void OnClickedOpenFile();
	afx_msg void OnClickedRun();
	afx_msg void OnEnChangeEdit3();	
	afx_msg void OnEnChangeResultEdit();
};
