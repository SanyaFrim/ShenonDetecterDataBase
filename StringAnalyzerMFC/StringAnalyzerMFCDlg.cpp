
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
	ON_WM_DESTROY()
	ON_EN_CHANGE(IDC_EDIT1, &CStringAnalyzerMFCDlg::OnInputChanged)
	ON_COMMAND(ID_APP_STATS, &CStringAnalyzerMFCDlg::OnStatistics)
	ON_COMMAND(ID_APP_USERS, &CStringAnalyzerMFCDlg::OnUsers)
	ON_COMMAND(ID_APP_SESSIONS, &CStringAnalyzerMFCDlg::OnSessions)
	ON_COMMAND(ID_APP_PERSONAL, &CStringAnalyzerMFCDlg::OnPersonalHistory)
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

	CDialogEx::OnInitDialog();
	m_menu.LoadMenu(IDR_MENU1);
	if (m_userRole == L"admin")
	{
		m_adminMenu.CreatePopupMenu();
		m_adminMenu.AppendMenu(MF_STRING, ID_APP_STATS, L"Статистика");
		m_adminMenu.AppendMenu(MF_STRING, ID_APP_USERS, L"Пользователи");
		m_adminMenu.AppendMenu(MF_STRING, ID_APP_SESSIONS, L"Сеансы");
		m_adminMenu.AppendMenu(MF_STRING, ID_APP_PERSONAL, L"Моя история");
		m_menu.AppendMenu(MF_POPUP, (UINT_PTR)m_adminMenu.Detach(), L"Администрирование");
		SetDlgItemText(IDC_BUTTON3, L"Общая история");
	}
	else SetDlgItemText(IDC_BUTTON3, L"Моя история");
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

	try
	{
		CRecordset rs(m_db);
		rs.Open(CRecordset::forwardOnly, L"SELECT SID FROM APP_START");
		CString id;
		if (!rs.IsEOF()) rs.GetFieldValue((short)0, id);
		m_sessionId = _ttoi(id);
		rs.Close();
	}
	catch (CDBException* e)
	{
		AfxMessageBox(e->m_strError);
		e->Delete();
	}
	if (m_sessionId <= 0)
	{
		AfxMessageBox(L"Не удалось открыть сеанс.");
		EndDialog(IDCANCEL);
		return FALSE;
	}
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

void CStringAnalyzerMFCDlg::SaveResultToDB(CDatabase& db, const std::string& line, const Result& r)
{
	CString cLine(CA2T(line.c_str()));
	CString cVerdict(CA2T(r.verdict.c_str()));

	cLine = EscapeSqlString(cLine);
	cVerdict = EscapeSqlString(cVerdict);

	CString strH, strHnorm;
	strH.Format(_T("%.6f"), r.H);
	strHnorm.Format(_T("%.6f"), r.Hnorm);
	strH.Replace(_T(","), _T("."));
	strHnorm.Replace(_T(","), _T("."));

	CString strFileId = (m_currentFileId > 0) ? CString() : _T("NULL");
	if (m_currentFileId > 0) strFileId.Format(_T("%d"), m_currentFileId);

	int sessId = m_sessionId;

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
		r.letters, r.digits, r.spaces, r.specials,
		(int)r.repeatedPattern, (int)r.monotonicSequence,
		(int)r.onlyHex, (int)r.onlyBase64Chars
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
	bool dbConnected = true;
	int skipped = 0;
	while (std::getline(ss, line))
	{
		if (!line.empty() && line.back() == '\r')
		{
			line.pop_back();
		}
		if (line.empty())
			continue;

		Result r = analyzeString(line);
		if (line.size() > 4000) ++skipped;
		else if (dbConnected)
		{
			try { SaveResultToDB(*m_db, line, r); }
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
	if (!dbConnected) finalOutput += L"Запись прервана. Строка с ошибкой и последующие строки не сохранены.\r\n";
	if (skipped) AfxMessageBox(L"Строки длиннее 4000 байт проанализированы без записи в базу.");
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
	if (fileSize > INT_MAX || path.GetLength() > 255)
	{
		AfxMessageBox(L"Размер файла или длина пути превышает ограничение базы.");
		return;
	}
	CString encoding = L"UTF-8";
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
		encoding = L"UTF-16LE";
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
			encoding = L"ANSI";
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

	try
	{
		CString sql, id;
		sql.Format(L"SELECT FID FROM APP_FILE('%s','%s',%I64u)",
			(LPCTSTR)EscapeSqlString(path), (LPCTSTR)encoding, fileSize);
		CRecordset rs(m_db);
		rs.Open(CRecordset::forwardOnly, sql);
		if (!rs.IsEOF()) rs.GetFieldValue((short)0, id);
		rs.Close();
		if (_ttoi(id) <= 0) return;
		SetDlgItemText(IDC_EDIT1, text);
		m_currentFileId = _ttoi(id);
	}
	catch (CDBException* e)
	{
		AfxMessageBox(e->m_strError);
		e->Delete();
	}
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

	if (!pStatic1 || !pEdit1 || !pButton1 || !pButton2 || !pButton3 || !pButton4 ||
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
void CStringAnalyzerMFCDlg::OnInputChanged()
{
	m_currentFileId = -1;
}

void CStringAnalyzerMFCDlg::OnClose()
{
	CDialogEx::OnClose();
}

void CStringAnalyzerMFCDlg::OnDestroy()
{
	if (m_sessionId > 0 && m_db && m_db->IsOpen())
	{
		try
		{
			CString sql;
			sql.Format(L"EXECUTE PROCEDURE APP_FINISH(%d)", m_sessionId);
			m_db->ExecuteSQL(sql);
		}
		catch (CDBException* e)
		{
			AfxMessageBox(e->m_strError);
			e->Delete();
		}
	}
	CDialogEx::OnDestroy();
}

void CStringAnalyzerMFCDlg::OnBnClickedButton3()
{
	ShowHistory(m_userRole != L"admin");
}

void CStringAnalyzerMFCDlg::OnPersonalHistory()
{
	ShowHistory(true);
}

void CStringAnalyzerMFCDlg::ShowHistory(bool personal)
{
	try
	{
		CString sql = L"SELECT FIRST 100 ID,TEXT,LENGTH_N,UNIQUE_K,ENTROPY_H,"
			L"ENTROPY_NORM,NAME,FILENAME,CREATED_AT FROM ";
		sql += (personal || m_userRole != L"admin") ? L"MY_ANALYSES" : L"APP_HISTORY";
		sql += L" ORDER BY ID DESC";
		CRecordset rs(m_db);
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


void CStringAnalyzerMFCDlg::ShowAdminReport(LPCTSTR sql, LPCTSTR headings, int columns)
{
	if (m_userRole != L"admin") return;
	try
	{
		CRecordset rs(m_db);
		rs.Open(CRecordset::forwardOnly, sql);
		CString report(headings);
		while (!rs.IsEOF())
		{
			report += L"\r\n";
			for (short i = 0; i < columns; ++i)
			{
				CString value;
				rs.GetFieldValue(i, value);
				if (i) report += L"  |  ";
				report += value.IsEmpty() ? L"—" : (LPCTSTR)value;
			}
			rs.MoveNext();
		}
		SetDlgItemText(IDC_EDIT2, report);
	}
	catch (CDBException* e)
	{
		AfxMessageBox(e->m_strError);
		e->Delete();
	}
}

void CStringAnalyzerMFCDlg::OnStatistics()
{
	ShowAdminReport(L"SELECT TOTAL_SESSIONS,TOTAL_FILES,TOTAL_ANALYSES,AVG_ENTROPY,MAX_ENTROPY FROM GET_FULL_STATS",
		L"Сеансы  |  Файлы  |  Анализы  |  Средняя энтропия  |  Максимальная энтропия", 5);
}

void CStringAnalyzerMFCDlg::OnSessions()
{
	ShowAdminReport(L"SELECT FIRST 100 S.ID,U.LOGIN,S.START_TIME,S.END_TIME FROM SESSIONS S "
		L"LEFT JOIN APP_USERS U ON U.ID=S.USER_ID ORDER BY S.ID DESC",
		L"Сеанс  |  Пользователь  |  Начало  |  Завершение", 4);
}

void CStringAnalyzerMFCDlg::OnUsers()
{
	ShowAdminReport(L"SELECT ID,LOGIN,ROLE,FB_USERNAME FROM APP_USERS ORDER BY ID",
		L"ID  |  Логин  |  Роль  |  Учётная запись РЕД БД", 4);
}
