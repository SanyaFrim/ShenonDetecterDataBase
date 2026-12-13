
// StringAnalyzerMFCDlg.h: файл заголовка
//
#include <afxdb.h>
#include <string>
#include "Mylogic.h"

#pragma once


// Диалоговое окно CStringAnalyzerMFCDlg
class CStringAnalyzerMFCDlg : public CDialogEx
{
// Создание
public:
	CMenu m_menu;
	CString m_savePath;
	CDatabase* m_db = nullptr; // Соединение живёт до уничтожения loginDlg
	void OnDestroy();
	void OnInputChanged();
	void OnStatistics();
	void OnUsers();
	void OnSessions();
	void OnPersonalHistory();
	void ShowHistory(bool personal);
	void ShowAdminReport(LPCTSTR sql, LPCTSTR headings, int columns);
	int m_sessionId = -1;       // ID текущей сессии из таблицы sessions
	int m_currentFileId = -1;   // ID загруженного файла из таблицы files (-1 если ручной ввод)
	void SaveResultToDB(CDatabase& db, const std::string& line, const Result& r);
	CStringAnalyzerMFCDlg(CWnd* pParent = nullptr);	// стандартный конструктор
	CMenu m_adminMenu;
	CString m_userLogin;      
	CString m_userRole;
// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_STRINGANALYZERMFC_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// поддержка DDX/DDV


// Реализация
protected:
	HICON m_hIcon;

	// Созданные функции схемы сообщений
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton3();
	afx_msg void OnEnChangeEdit2();
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnFileSave();
	afx_msg void On32772();
	afx_msg void OnFileSaveAs();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnClose();
	afx_msg void OnBnClickedButton4();
};
