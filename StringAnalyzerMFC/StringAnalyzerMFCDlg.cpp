
// StringAnalyzerMFCDlg.cpp: файл реализации
//

#include "pch.h"
#include "framework.h"
#include "StringAnalyzerMFC.h"
#include "StringAnalyzerMFCDlg.h"
#include "afxdialogex.h"
#include "Mylogic.h"
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <afxdb.h>
#include "CLoginDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// Диалоговое окно CAboutDlg используется для описания сведений о приложении

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // поддержка DDX/DDV

// Реализация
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


// Диалоговое окно CStringAnalyzerMFCDlg



CStringAnalyzerMFCDlg::CStringAnalyzerMFCDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_STRINGANALYZERMFC_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CStringAnalyzerMFCDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CStringAnalyzerMFCDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_EN_CHANGE(IDC_EDIT2, &CStringAnalyzerMFCDlg::OnEnChangeEdit2)

	ON_BN_CLICKED(IDC_BUTTON1, &CStringAnalyzerMFCDlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CStringAnalyzerMFCDlg::OnBnClickedButton2)
	ON_COMMAND(ID_32771, &CStringAnalyzerMFCDlg::OnFileSave)
	ON_COMMAND(ID_32772, &CStringAnalyzerMFCDlg::On32772)
	ON_COMMAND(ID_FILE_SAVE_AS, &CStringAnalyzerMFCDlg::OnFileSaveAs)
	ON_WM_SIZE()
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUTTON3, &CStringAnalyzerMFCDlg::OnBnClickedButton3)
	ON_BN_CLICKED(IDC_BUTTON4, &CStringAnalyzerMFCDlg::OnBnClickedButton4)
END_MESSAGE_MAP()



// Обработчики сообщений CStringAnalyzerMFCDlg

BOOL CStringAnalyzerMFCDlg::OnInitDialog()
{
	// 1. Показываем логин и роль в заголовке окна
	CString title;
	title.Format(_T("Анализатор энтропии Шеннона — Пользователь: %s [%s]"),
		(LPCTSTR)m_userLogin, (LPCTSTR)m_userRole);
	SetWindowText(title);

	// 2. Разграничение прав: скрываем или блокируем кнопку "История из БД" для обычного юзера
	if (m_userRole != _T("admin"))
	{
		CWnd* pBtnHistory = GetDlgItem(IDC_BUTTON3);
		if (pBtnHistory)
		{
			pBtnHistory->EnableWindow(FALSE); // Кнопка станет серой и неактивной
			// Либо можно вообще скрыть её: pBtnHistory->ShowWindow(SW_HIDE);
		}
	}

	CDialogEx::OnInitDialog();
	m_menu.LoadMenu(IDR_MENU1);
	ShowWindow(SW_MAXIMIZE);
	SetMenu(&m_menu);

	// Добавление пункта "О программе..." в системное меню.

	// IDM_ABOUTBOX должен быть в пределах системной команды.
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

	// Задает значок для этого диалогового окна.  Среда делает это автоматически,
	//  если главное окно приложения не является диалоговым
	SetIcon(m_hIcon, TRUE);			// Крупный значок
	SetIcon(m_hIcon, FALSE);		// Мелкий значок

	// TODO: добавьте дополнительную инициализацию
	try
	{
		CDatabase db;
		CString connStr = _T("DRIVER={Firebird/InterBase(r) driver};DBNAME=localhost:C:\\database\\DATABASE.FDB;UID=SYSDBA;PWD=masterkey;CHARSET=UTF8;");
		if (db.OpenEx(connStr, CDatabase::noOdbcDialog))
		{
			CString sqlSess;
			if (m_userId > 0)
				sqlSess.Format(_T("INSERT INTO sessions (os_info, user_id) VALUES ('Windows (MFC Client)', %d)"), m_userId);
			else
				sqlSess = _T("INSERT INTO sessions (os_info) VALUES ('Windows (MFC Client)')");

			db.ExecuteSQL(sqlSess);

			CRecordset rs(&db);
			rs.Open(CRecordset::forwardOnly, _T("SELECT MAX(id) FROM sessions"));
			if (!rs.IsEOF())
			{
				CString strId;
				rs.GetFieldValue((short)0, strId);
				m_sessionId = _ttoi(strId);
			}
			rs.Close();
			db.Close();
		}
	}
	catch (CDBException* e) { e->Delete(); }


	return TRUE;  // возврат значения TRUE, если фокус не передан элементу управления
}

void CStringAnalyzerMFCDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// При добавлении кнопки свертывания в диалоговое окно нужно воспользоваться приведенным ниже кодом,
//  чтобы нарисовать значок.  Для приложений MFC, использующих модель документов или представлений,
//  это автоматически выполняется рабочей областью.

void CStringAnalyzerMFCDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // контекст устройства для рисования

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Выравнивание значка по центру клиентского прямоугольника
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Нарисуйте значок
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// Система вызывает эту функцию для получения отображения курсора при перемещении
//  свернутого окна.
HCURSOR CStringAnalyzerMFCDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CStringAnalyzerMFCDlg::OnEnChangeEdit2()
{
	// TODO:  Если это элемент управления RICHEDIT, то элемент управления не будет
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// функция и вызов CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Добавьте код элемента управления
}
CString EscapeSqlString(const CString& str)
{
	CString res = str;
	res.Replace(_T("'"), _T("''"));
	return res;
}

int ExtractIntAfter(const std::string& text, const std::string& key)
{
	size_t pos = text.find(key);
	if (pos == std::string::npos) return 0;
	pos += key.length();
	return std::atoi(text.c_str() + pos);
}

void CStringAnalyzerMFCDlg::SaveResultToDB(CDatabase& db, const std::string& line, const Result& r)
{
	CString cLine(CA2T(line.c_str()));
	CString cVerdict(CA2T(r.verdict.c_str()));

	if (cLine.GetLength() > 3800) cLine = cLine.Left(3800);
	cLine = EscapeSqlString(cLine);
	cVerdict = EscapeSqlString(cVerdict);

	// Извлекаем статистику символов и признаки из пояснения r.explanation
	int letters = ExtractIntAfter(r.explanation, "букв = ");
	int digits = ExtractIntAfter(r.explanation, "цифр = ");
	int spaces = ExtractIntAfter(r.explanation, "пробелов = ");
	int specials = ExtractIntAfter(r.explanation, "спецсимволов = ");

	int hasRepeat = (r.explanation.find("повторяющийся шаблон") != std::string::npos) ? 1 : 0;
	int isMonotonic = (r.explanation.find("монотон") != std::string::npos || r.verdict.find("цифровая последовательность") != std::string::npos) ? 1 : 0;
	int isHex = (r.explanation.find("hex-символов") != std::string::npos) ? 1 : 0;
	int isBase64 = (r.explanation.find("Base64") != std::string::npos) ? 1 : 0;

	CString strH, strHnorm;
	strH.Format(_T("%.6f"), r.H);
	strHnorm.Format(_T("%.6f"), r.Hnorm);
	strH.Replace(_T(","), _T("."));
	strHnorm.Replace(_T(","), _T("."));

	CString strFileId = (m_currentFileId > 0) ? CString() : _T("NULL");
	if (m_currentFileId > 0) strFileId.Format(_T("%d"), m_currentFileId);

	int sessId = (m_sessionId > 0) ? m_sessionId : 1;

	CString sql;
	sql.Format(
		_T("EXECUTE PROCEDURE ADD_ANALYSIS_RECORD(%d, %s, '%s', '%s', %d, %d, %s, %s, %d, %d, %d, %d, %d, %d, %d, %d)"),
		sessId,
		(LPCTSTR)strFileId,
		(LPCTSTR)cVerdict,
		(LPCTSTR)cLine,
		r.N,
		r.K,
		(LPCTSTR)strH,
		(LPCTSTR)strHnorm,
		letters,
		digits,
		spaces,
		specials,
		hasRepeat,
		isMonotonic,
		isHex,
		isBase64
	);

	db.ExecuteSQL(sql);
}



void CStringAnalyzerMFCDlg::OnBnClickedButton1()
{
	CString inputCString;

	// Берём текст из поля ввода
	GetDlgItemText(IDC_EDIT1, inputCString);

	// CString -> std::string
	CT2A converted(inputCString);
	std::string inputText(converted);

	// Поток для чтения строк
	std::stringstream ss(inputText);

	std::string line;

	CString finalOutput;

	int lineNumber = 1;
	CDatabase db;
	bool dbConnected = false;
	try
	{
		CString connStr = _T("DRIVER={Firebird/InterBase(r) driver};DBNAME=localhost:C:\\database\\DATABASE.FDB;UID=SYSDBA;PWD=masterkey;CHARSET=UTF8;");
		dbConnected = db.OpenEx(connStr, CDatabase::noOdbcDialog);
	}
	catch (CDBException* e)
	{
		AfxMessageBox(_T("Ошибка подключения к БД: ") + e->m_strError);
		e->Delete();
	}

	// Читаем построчно
	while (std::getline(ss, line))
	{
		if (!line.empty() && line.back() == '\r')
		{
			line.pop_back();
		}
		if (line.empty())
			continue;

		Result r = analyzeString(line);
		if (dbConnected)
		{
			try { SaveResultToDB(db, line, r); }
			catch (CDBException* e)
			{
				AfxMessageBox(_T("Ошибка записи в БД: ") + e->m_strError);
				e->Delete();
				dbConnected = false;
			}
		}


		CString temp;

		temp.Format(
			_T("Строка %d:\r\n")
			_T("Текст: %S\r\n")
			_T("N = %d\r\n")
			_T("K = %d\r\n")
			_T("H = %.4f\r\n")
			_T("Hnorm = %.4f\r\n")
			_T("Вердикт: %S\r\n")
			_T("Пояснение: %S\r\n")
			_T("-----------------------------------\r\n\r\n"),

			lineNumber,
			line.c_str(),
			r.N,
			r.K,
			r.H,
			r.Hnorm,
			r.verdict.c_str(),
			r.explanation.c_str()
		);

		finalOutput += temp;

		lineNumber++;
	}
	if (dbConnected) db.Close();
	// Выводим всё во второе поле
	SetDlgItemText(IDC_EDIT2, finalOutput);
}
void CStringAnalyzerMFCDlg::OnBnClickedButton2()
{
	CFileDialog dlg(
		TRUE,
		_T("txt"),
		NULL,
		OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
		_T("Text files (*.txt)|*.txt|All files (*.*)|*.*||")
	);

	if (dlg.DoModal() != IDOK)
		return;

	CString path = dlg.GetPathName();
		m_loadedFilePath = path;


	CFile file;
	if (!file.Open(path, CFile::modeRead | CFile::typeBinary))
	{
		AfxMessageBox(_T("Не удалось открыть файл."));
		return;
	}

	ULONGLONG fileSize = file.GetLength();

	if (fileSize == 0)
	{
		file.Close();
		AfxMessageBox(_T("Файл пустой."));
		return;
	}
	m_currentFileId = -1;
	m_currentFileId = -1;
	try
	{
		CDatabase db;
		CString connStr = _T("DRIVER={Firebird/InterBase(r) driver};DBNAME=localhost:C:\\database\\DATABASE.FDB;UID=SYSDBA;PWD=masterkey;CHARSET=UTF8;");
		if (db.OpenEx(connStr, CDatabase::noOdbcDialog))
		{
			CString safePath = EscapeSqlString(path);
			CString sql;
			sql.Format(_T("INSERT INTO files (filename, encoding, size_bytes) VALUES ('%s', 'UTF-8/ANSI', %I64u)"), (LPCTSTR)safePath, fileSize);
			db.ExecuteSQL(sql);

			CRecordset rs(&db);
			rs.Open(CRecordset::forwardOnly, _T("SELECT MAX(id) FROM files"));
			if (!rs.IsEOF())
			{
				CString strFileId;
				rs.GetFieldValue((short)0, strFileId);
				m_currentFileId = _ttoi(strFileId);
			}
			rs.Close();
			db.Close();
		}
	}
	catch (CDBException* e) { e->Delete(); }

	std::vector<char> buffer((size_t)fileSize);
	file.Read(buffer.data(), (UINT)fileSize);
	file.Close();

	CString text;

	// UTF-8 BOM
	if (buffer.size() >= 3 &&
		(unsigned char)buffer[0] == 0xEF &&
		(unsigned char)buffer[1] == 0xBB &&
		(unsigned char)buffer[2] == 0xBF)
	{
		int size = MultiByteToWideChar(
			CP_UTF8,
			0,
			buffer.data() + 3,
			(int)buffer.size() - 3,
			NULL,
			0
		);

		MultiByteToWideChar(
			CP_UTF8,
			0,
			buffer.data() + 3,
			(int)buffer.size() - 3,
			text.GetBuffer(size),
			size
		);

		text.ReleaseBuffer(size);
	}
	// UTF-16 LE BOM
	else if (buffer.size() >= 2 &&
		(unsigned char)buffer[0] == 0xFF &&
		(unsigned char)buffer[1] == 0xFE)
	{
		int wcharCount = ((int)buffer.size() - 2) / 2;
		text = CString((wchar_t*)(buffer.data() + 2), wcharCount);
	}
	// Без BOM: сначала пробуем UTF-8
	else
	{
		int size = MultiByteToWideChar(
			CP_UTF8,
			MB_ERR_INVALID_CHARS,
			buffer.data(),
			(int)buffer.size(),
			NULL,
			0
		);

		if (size > 0)
		{
			MultiByteToWideChar(
				CP_UTF8,
				0,
				buffer.data(),
				(int)buffer.size(),
				text.GetBuffer(size),
				size
			);

			text.ReleaseBuffer(size);
		}
		else
		{
			// Если это не UTF-8, читаем как ANSI / Windows-1251
			size = MultiByteToWideChar(
				CP_ACP,
				0,
				buffer.data(),
				(int)buffer.size(),
				NULL,
				0
			);

			MultiByteToWideChar(
				CP_ACP,
				0,
				buffer.data(),
				(int)buffer.size(),
				text.GetBuffer(size),
				size
			);

			text.ReleaseBuffer(size);
		}
	}

	SetDlgItemText(IDC_EDIT1, text);
}


void CStringAnalyzerMFCDlg::OnFileSave()
{
	CString text;
	GetDlgItemText(IDC_EDIT2, text);

	if (m_savePath.IsEmpty())
	{
		CFileDialog dlg(
			FALSE,
			_T("txt"),
			_T("document.txt"),
			OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
			_T("Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*||")
		);

		if (dlg.DoModal() != IDOK)
			return;

		m_savePath = dlg.GetPathName();
	}

	CStdioFile file;

	if (file.Open(m_savePath, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
	{
		file.WriteString(text);
		file.Close();

		AfxMessageBox(_T("Файл сохранён"));
	}
	else
	{
		AfxMessageBox(_T("Не удалось сохранить файл"));
	}
}

void CStringAnalyzerMFCDlg::On32772()
{
	// TODO: добавьте свой код обработчика команд
	EndDialog(IDOK);
}

void CStringAnalyzerMFCDlg::OnFileSaveAs()
{
	// TODO: добавьте свой код обработчика команд
	CString text;
	GetDlgItemText(IDC_EDIT2, text);

	CFileDialog dlg(
		FALSE,
		_T("txt"),
		_T("document.txt"),
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		_T("Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*||")
	);

	if (dlg.DoModal() != IDOK)
		return;

	m_savePath = dlg.GetPathName();

	CStdioFile file;

	if (file.Open(m_savePath, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
	{
		file.WriteString(text);
		file.Close();

		AfxMessageBox(_T("Файл сохранён как"));
	}
	else
	{
		AfxMessageBox(_T("Не удалось сохранить файл"));
	}
}
void CStringAnalyzerMFCDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (cx <= 0 || cy <= 0)
		return;

	CWnd* pStatic1 = GetDlgItem(IDC_STATIC1);
	CWnd* pEdit1 = GetDlgItem(IDC_EDIT1);

	CWnd* pButton1 = GetDlgItem(IDC_BUTTON1);
	CWnd* pButton2 = GetDlgItem(IDC_BUTTON2);
	CWnd* pButton3 = GetDlgItem(IDC_BUTTON3);
	CWnd* pButton4 = GetDlgItem(IDC_BUTTON4);

	CWnd* pStatic2 = GetDlgItem(IDC_STATIC2);
	CWnd* pEdit2 = GetDlgItem(IDC_EDIT2);

	CWnd* pOk = GetDlgItem(IDOK);
	CWnd* pCancel = GetDlgItem(IDCANCEL);

	if (!pStatic1 || !pEdit1 || !pButton1 || !pButton2 ||
		!pStatic2 || !pEdit2 || !pOk || !pCancel)
		return;

	int margin = 20;
	int gap = 10;

	int staticH = 25;
	int buttonH = 40;
	int bottomButtonH = 40;

	int y = margin;

	// STATIC 1
	pStatic1->MoveWindow(
		margin,
		y,
		cx - margin * 2,
		staticH
	);

	y += staticH + gap;

	// EDIT 1
	int edit1H = cy / 5;

	pEdit1->MoveWindow(
		margin,
		y,
		cx - margin * 2,
		edit1H
	);

	y += edit1H + gap;

	// BUTTONS
	int buttonW = (cx - margin * 2 - gap * 3) / 4;

	pButton1->MoveWindow(margin, y, buttonW, buttonH);
	pButton2->MoveWindow(margin + buttonW + gap, y, buttonW, buttonH);
	pButton3->MoveWindow(margin + (buttonW + gap) * 2, y, buttonW, buttonH);
	pButton4->MoveWindow(margin + (buttonW + gap) * 3, y, buttonW, buttonH);

	y += buttonH + gap;

	// STATIC 2
	pStatic2->MoveWindow(
		margin,
		y,
		cx - margin * 2,
		staticH
	);

	y += staticH + gap;

	// EDIT 2
	int bottomArea = margin + bottomButtonH + margin;

	pEdit2->MoveWindow(
		margin,
		y,
		cx - margin * 2,
		cy - y - bottomArea
	);

	// OK / CANCEL
	int okW = 100;
	int okY = cy - margin - bottomButtonH;

	pOk->MoveWindow(
		cx - margin - okW * 2 - gap,
		okY,
		okW,
		bottomButtonH
	);

	pCancel->MoveWindow(
		cx - margin - okW,
		okY,
		okW,
		bottomButtonH
	);

}
void CStringAnalyzerMFCDlg::OnClose()
{
	if (m_sessionId > 0)
	{
		try
		{
			CDatabase db;
			CString connStr = _T("DRIVER={Firebird/InterBase(r) driver};DBNAME=localhost:C:\\database\\DATABASE.FDB;UID=SYSDBA;PWD=masterkey;CHARSET=UTF8;");
			if (db.OpenEx(connStr, CDatabase::noOdbcDialog))
			{
				CString sql;
				sql.Format(_T("UPDATE sessions SET end_time = CURRENT_TIMESTAMP WHERE id = %d"), m_sessionId);
				db.ExecuteSQL(sql);
				db.Close();
			}
		}
		catch (CDBException* e) { e->Delete(); }
	}
	CDialogEx::OnClose();
}

void CStringAnalyzerMFCDlg::OnBnClickedButton3()
{
	// TODO: добавьте свой код обработчика уведомлений
	CDatabase db;
	CString connStr = _T("DRIVER={Firebird/InterBase(r) driver};DBNAME=localhost:C:\\database\\DATABASE.FDB;UID=SYSDBA;PWD=masterkey;CHARSET=UTF8;");

	try
	{
		if (!db.OpenEx(connStr, CDatabase::noOdbcDialog))
			return;

		// Выбираем последние 100 записей, подтягивая название вердикта и имя файла
		CString sql = _T(
			"SELECT FIRST 100 "
			"a.ID, a.TEXT, a.LENGTH_N, a.UNIQUE_K, a.ENTROPY_H, a.ENTROPY_NORM, "
			"v.NAME, f.FILENAME, a.CREATED_AT "
			"FROM ANALYSES a "
			"LEFT JOIN VERDICTS v ON a.VERDICT_ID = v.ID "
			"LEFT JOIN FILES f ON a.FILE_ID = f.ID "
			"ORDER BY a.ID DESC"
		);

		CRecordset rs(&db);
		rs.Open(CRecordset::forwardOnly, sql);

		CString historyOutput;
		int count = 0;

		while (!rs.IsEOF())
		{
			CString strId, strText, strN, strK, strH, strHnorm, strVerdict, strFile, strDate;

			rs.GetFieldValue((short)0, strId);
			rs.GetFieldValue((short)1, strText);
			rs.GetFieldValue((short)2, strN);
			rs.GetFieldValue((short)3, strK);
			rs.GetFieldValue((short)4, strH);
			rs.GetFieldValue((short)5, strHnorm);
			rs.GetFieldValue((short)6, strVerdict);
			rs.GetFieldValue((short)7, strFile);
			rs.GetFieldValue((short)8, strDate);

			if (strFile.IsEmpty())
				strFile = _T("Ручной ввод");

			CString item;
			item.Format(
				_T("[ID: %s] %s\r\n")
				_T("Источник: %s\r\n")
				_T("Текст: %s\r\n")
				_T("N = %s | K = %s | H = %s | Hnorm = %s\r\n")
				_T("Вердикт: %s\r\n")
				_T("-----------------------------------\r\n\r\n"),
				(LPCTSTR)strId,
				(LPCTSTR)strDate,
				(LPCTSTR)strFile,
				(LPCTSTR)strText,
				(LPCTSTR)strN,
				(LPCTSTR)strK,
				(LPCTSTR)strH,
				(LPCTSTR)strHnorm,
				(LPCTSTR)strVerdict
			);

			historyOutput += item;
			count++;
			rs.MoveNext();
		}

		rs.Close();
		db.Close();

		if (count == 0)
			historyOutput = _T("В базе данных пока нет сохранённых записей.");

		SetDlgItemText(IDC_EDIT2, historyOutput);
	}
	catch (CDBException* e)
	{
		AfxMessageBox(_T("Ошибка чтения истории из БД: ") + e->m_strError);
		e->Delete();
	}

}

void CStringAnalyzerMFCDlg::OnBnClickedButton4()
{
	SetDlgItemText(IDC_EDIT2, _T(""));
}

