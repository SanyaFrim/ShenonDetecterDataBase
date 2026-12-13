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
	login.MakeUpper();
	if (login == L"ADMIN" || login == L"USER") login = L"ANALYZER_" + login;
	if (login.IsEmpty() || login.GetLength() > 31 ||
		login.SpanIncluding(L"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_") != login ||
		password.IsEmpty() || password.FindOneOf(L";{}\r\n") >= 0)
	{
		AfxMessageBox(L"Введите логин РЕД БД и пароль без символов ; { }.");
		return;
	}

	const bool admin = IsDlgButtonChecked(IDC_ADMIN_LOGIN) == BST_CHECKED;
	CString connection;
	connection.Format(L"DRIVER={Firebird/InterBase(r) driver};DBNAME=localhost:C:\\database\\DATABASE.FDB;"
		L"CHARSET=UTF8;UID=%s;PWD=%s;ROLE=%s;", (LPCTSTR)login, (LPCTSTR)password,
		admin ? L"APP_ADMIN" : L"APP_USER");
	SetDlgItemText(IDC_EDIT2, L"");
	try
	{
		if (!m_db.OpenEx(connection, CDatabase::noOdbcDialog))
		{
			AfxMessageBox(L"Не удалось подключиться к РЕД БД.");
			return;
		}
		CRecordset rs(&m_db);
		rs.Open(CRecordset::forwardOnly, L"SELECT LOGIN, ROLE FROM APP_PROFILE");
		if (!rs.IsEOF())
		{
			rs.GetFieldValue((short)0, m_userLogin);
			rs.GetFieldValue((short)1, m_userRole);
			m_userRole.Trim();
			rs.Close();
			CDialogEx::OnOK();
			return;
		}
		rs.Close();
	}
	catch (CDBException* e)
	{
		e->Delete();
	}
	if (m_db.IsOpen()) m_db.Close();
	AfxMessageBox(L"Вход не выполнен. Проверьте логин, пароль, выбранную роль и доступность РЕД БД.");
}

void CLoginDlg::OnBnClickedCancel()
{
	// TODO: добавьте свой код обработчика уведомлений
	CDialogEx::OnCancel();
}
