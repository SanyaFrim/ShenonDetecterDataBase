// CLoginDlg.cpp: файл реализации
//

#include "pch.h"
#include "StringAnalyzerMFC.h"
#include "afxdialogex.h"
#include "CLoginDlg.h"
#include <afxdb.h>


// Диалоговое окно CLoginDlg

IMPLEMENT_DYNAMIC(CLoginDlg, CDialogEx)

CLoginDlg::CLoginDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG1, pParent)
{

}

CLoginDlg::~CLoginDlg()
{
}

void CLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CLoginDlg, CDialogEx)
	ON_EN_CHANGE(IDC_EDIT1, &CLoginDlg::OnEnChangeEdit1)
	ON_EN_CHANGE(IDC_EDIT2, &CLoginDlg::OnEnChangeEdit2)
	ON_BN_CLICKED(IDOK, &CLoginDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CLoginDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// Обработчики сообщений CLoginDlg

void CLoginDlg::OnEnChangeEdit1() // ЛОГИН
{
	// TODO:  Если это элемент управления RICHEDIT, то элемент управления не будет
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// функция и вызов CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Добавьте код элемента управления
}

void CLoginDlg::OnEnChangeEdit2() // Пароль
{
	// TODO:  Если это элемент управления RICHEDIT, то элемент управления не будет
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// функция и вызов CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Добавьте код элемента управления
}

void CLoginDlg::OnBnClickedOk()
{
	CString login, password;
	GetDlgItemText(IDC_EDIT1, login);
	GetDlgItemText(IDC_EDIT2, password);

	login.Trim();
	if (login.IsEmpty() || password.IsEmpty())
	{
		AfxMessageBox(_T("Введите логин и пароль."));
		return;
	}

	CString safeLogin = login;
	CString safePass = password;
	safeLogin.Replace(_T("'"), _T("''"));
	safePass.Replace(_T("'"), _T("''"));

	CDatabase db;
	CString connStr = _T("DRIVER={Firebird/InterBase(r) driver};DBNAME=localhost:C:\\database\\DATABASE.FDB;UID=SYSDBA;PWD=masterkey;CHARSET=UTF8;");

	try
	{
		if (!db.OpenEx(connStr, CDatabase::noOdbcDialog))
			return;

		CString sql;
		sql.Format(_T("SELECT ID, ROLE FROM USERS WHERE LOGIN = '%s' AND PASSWORD_HASH = '%s'"),
			(LPCTSTR)safeLogin, (LPCTSTR)safePass);

		CRecordset rs(&db);
		rs.Open(CRecordset::forwardOnly, sql);

		if (!rs.IsEOF())
		{
			CString strId, strRole;
			rs.GetFieldValue((short)0, strId);
			rs.GetFieldValue((short)1, strRole);
			strRole.Trim(); // Убираем лишние пробелы Firebird

			m_userId = _ttoi(strId);
			m_userLogin = login;
			m_userRole = strRole;

			rs.Close();
			db.Close();
			CDialogEx::OnOK();
		}
		else
		{
			rs.Close();
			db.Close();
			AfxMessageBox(_T("Неверный логин или пароль!"));
		}
	}
	catch (CDBException* e)
	{
		AfxMessageBox(_T("Ошибка подключения к БД: ") + e->m_strError);
		e->Delete();
	}
}

void CLoginDlg::OnBnClickedCancel()
{
	// TODO: добавьте свой код обработчика уведомлений
	CDialogEx::OnCancel();
}
