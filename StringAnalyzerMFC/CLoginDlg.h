#pragma once
#include "afxdialogex.h"


// Диалоговое окно CLoginDlg

class CLoginDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLoginDlg)

public:
	CLoginDlg(CWnd* pParent = nullptr);   // стандартный конструктор
	virtual ~CLoginDlg();
	int m_userId = -1;
	CString m_userLogin;
	CString m_userRole;

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // поддержка DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnEnChangeEdit1();
	afx_msg void OnEnChangeEdit2();

	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
