#pragma once
#include "BrowserEngine.h"
#include <msclr/marshal_cppstd.h>

namespace BrowserSimulatorGUI {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace msclr::interop;

    public ref class MainForm : public Form {
    private:
        AuraBrowserEngine* engine;

        FlowLayoutPanel^ tabFlowPanel;
        Button^ btnNewTab;
        Button^ btnCloseTab;
        Button^ btnReopenTab;

        Button^ btnBack;
        Button^ btnForward;
        TextBox^ txtTitle;
        TextBox^ txtUrl;
        Button^ btnBookmark;
        Button^ btnGo;
        FlowLayoutPanel^ bookmarkFlowPanel;

        Label^ lblTabBadge;
        Label^ lblTitle;
        Label^ lblUrl;
        Label^ lblTime;

        Label^ lblHistCount;
        TextBox^ txtSearch;
        Button^ btnExport;
        Button^ btnClear;
        DataGridView^ dgvHistory;

        Label^ lblBackBadge;
        Label^ lblForwardBadge;
        ListBox^ listBack;
        ListBox^ listForward;

        Label^ lblTelemetryNodes;
        Label^ lblTelemetryOp;
        Label^ lblTelemetryBigO;

    public:
        MainForm() {
            engine = new AuraBrowserEngine();
            setupForm();
            updateScreen();
        }

    protected:
        ~MainForm() {
            if (engine) {
                delete engine;
                engine = nullptr;
            }
        }

    private:
        GraphicsPath^ CreateRoundedRect(System::Drawing::Rectangle rect, int radius) {
            GraphicsPath^ path = gcnew GraphicsPath();
            path->AddArc(rect.X, rect.Y, radius, radius, 180, 90);
            path->AddArc(rect.Right - radius, rect.Y, radius, radius, 270, 90);
            path->AddArc(rect.Right - radius, rect.Bottom - radius, radius, radius, 0, 90);
            path->AddArc(rect.X, rect.Bottom - radius, radius, radius, 90, 90);
            path->CloseFigure();
            return path;
        }

        void OnFormPaint(Object^ sender, PaintEventArgs^ e) {
            e->Graphics->SmoothingMode = SmoothingMode::AntiAlias;
            System::Drawing::Rectangle rect = this->ClientRectangle;
            LinearGradientBrush^ bgGrad = gcnew LinearGradientBrush(
                rect,
                Color::FromArgb(9, 11, 16),
                Color::FromArgb(17, 15, 30),
                LinearGradientMode::ForwardDiagonal
            );
            e->Graphics->FillRectangle(bgGrad, rect);
        }

        void OnGlassCardPaint(Object^ sender, PaintEventArgs^ e) {
            Panel^ p = safe_cast<Panel^>(sender);
            e->Graphics->SmoothingMode = SmoothingMode::AntiAlias;
            System::Drawing::Rectangle rect = System::Drawing::Rectangle(0, 0, p->Width - 1, p->Height - 1);
            GraphicsPath^ path = CreateRoundedRect(rect, 16);
            p->Region = gcnew Drawing::Region(path);

            LinearGradientBrush^ cardGrad = gcnew LinearGradientBrush(
                rect,
                Color::FromArgb(20, 24, 36),
                Color::FromArgb(16, 19, 29),
                LinearGradientMode::Vertical
            );
            e->Graphics->FillPath(cardGrad, path);

            Pen^ borderPen = gcnew Pen(Color::FromArgb(44, 52, 76), 1.2f);
            e->Graphics->DrawPath(borderPen, path);
        }

        void OnAuroraHeroPaint(Object^ sender, PaintEventArgs^ e) {
            Panel^ p = safe_cast<Panel^>(sender);
            e->Graphics->SmoothingMode = SmoothingMode::AntiAlias;
            System::Drawing::Rectangle rect = System::Drawing::Rectangle(0, 0, p->Width - 1, p->Height - 1);
            GraphicsPath^ path = CreateRoundedRect(rect, 18);
            p->Region = gcnew Drawing::Region(path);

            LinearGradientBrush^ heroGrad = gcnew LinearGradientBrush(
                rect,
                Color::FromArgb(38, 33, 78),
                Color::FromArgb(17, 38, 64),
                LinearGradientMode::Horizontal
            );
            e->Graphics->FillPath(heroGrad, path);

            Pen^ neonPen = gcnew Pen(Color::FromArgb(129, 140, 248), 1.6f);
            e->Graphics->DrawPath(neonPen, path);
        }

        void OnStackItemDraw(Object^ sender, DrawItemEventArgs^ e) {
            if (e->Index < 0) return;
            ListBox^ lb = safe_cast<ListBox^>(sender);
            e->Graphics->SmoothingMode = SmoothingMode::AntiAlias;

            SolidBrush^ bgBrush = gcnew SolidBrush(Color::FromArgb(16, 19, 29));
            e->Graphics->FillRectangle(bgBrush, e->Bounds);

            System::Drawing::Rectangle itemRect = System::Drawing::Rectangle(
                e->Bounds.X + 2, e->Bounds.Y + 3, e->Bounds.Width - 6, e->Bounds.Height - 6
            );
            GraphicsPath^ itemPath = CreateRoundedRect(itemRect, 10);

            bool isTop = (e->Index == 0);
            Color fillColor = isTop ? Color::FromArgb(35, 43, 68) : Color::FromArgb(24, 29, 44);
            Color borderColor = isTop ? Color::FromArgb(99, 102, 241) : Color::FromArgb(40, 47, 66);

            e->Graphics->FillPath(gcnew SolidBrush(fillColor), itemPath);
            e->Graphics->DrawPath(gcnew Pen(borderColor, 1.0f), itemPath);

            String^ text = lb->Items[e->Index]->ToString();
            Drawing::Font^ itemFont = gcnew Drawing::Font(L"Segoe UI Semibold", 8.8f);
            SolidBrush^ textBrush = gcnew SolidBrush(Color::FromArgb(241, 245, 249));

            e->Graphics->DrawString(text, itemFont, textBrush, (float)(itemRect.X + 10), (float)(itemRect.Y + 7));

            if (isTop) {
                Drawing::Font^ badgeFont = gcnew Drawing::Font(L"Segoe UI", 7.5f, FontStyle::Bold);
                SolidBrush^ badgeBrush = gcnew SolidBrush(Color::FromArgb(56, 189, 248));
                e->Graphics->DrawString(L"TOP", badgeFont, badgeBrush, (float)(itemRect.Right - 36), (float)(itemRect.Y + 8));
            }
        }void setupForm() {
            Color bgInput = Color::FromArgb(26, 31, 46);
            Color accentViolet = Color::FromArgb(124, 58, 237);
            Color accentCyan = Color::FromArgb(56, 189, 248);
            Color accentEmerald = Color::FromArgb(16, 185, 129);
            Color accentAmber = Color::FromArgb(245, 158, 11);
            Color accentRose = Color::FromArgb(244, 63, 94);
            Color textPrimary = Color::FromArgb(248, 250, 252);
            Color textMuted = Color::FromArgb(148, 163, 184);

            this->Text = L"AuraBrowser Engine — Multi-Tab & Data Structures Simulator";
            this->Size = Drawing::Size(1220, 770);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::FromArgb(9, 11, 16);
            this->ForeColor = textPrimary;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->DoubleBuffered = true;
            this->Paint += gcnew PaintEventHandler(this, &MainForm::OnFormPaint);

            Panel^ tabStripCard = gcnew Panel();
            tabStripCard->Location = Point(20, 14);
            tabStripCard->Size = Drawing::Size(1162, 50);
            tabStripCard->BackColor = Color::FromArgb(18, 22, 33);
            tabStripCard->Paint += gcnew PaintEventHandler(this, &MainForm::OnGlassCardPaint);

            tabFlowPanel = gcnew FlowLayoutPanel();
            tabFlowPanel->Location = Point(12, 8);
            tabFlowPanel->Size = Drawing::Size(830, 34);
            tabFlowPanel->BackColor = Color::FromArgb(18, 22, 33);
            tabFlowPanel->WrapContents = false;
            tabFlowPanel->AutoScroll = true;

            btnNewTab = gcnew Button();
            btnNewTab->Text = L"+ New Tab";
            btnNewTab->BackColor = Color::FromArgb(30, 41, 59);
            btnNewTab->ForeColor = accentCyan;
            btnNewTab->FlatStyle = FlatStyle::Flat;
            btnNewTab->FlatAppearance->BorderSize = 0;
            btnNewTab->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            btnNewTab->Location = Point(852, 9);
            btnNewTab->Size = Drawing::Size(86, 32);
            btnNewTab->Cursor = Cursors::Hand;
            btnNewTab->Click += gcnew EventHandler(this, &MainForm::OnNewTabClick);

            btnCloseTab = gcnew Button();
            btnCloseTab->Text = L"Close Tab";
            btnCloseTab->BackColor = Color::FromArgb(55, 28, 38);
            btnCloseTab->ForeColor = accentRose;
            btnCloseTab->FlatStyle = FlatStyle::Flat;
            btnCloseTab->FlatAppearance->BorderSize = 0;
            btnCloseTab->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            btnCloseTab->Location = Point(944, 9);
            btnCloseTab->Size = Drawing::Size(84, 32);
            btnCloseTab->Cursor = Cursors::Hand;
            btnCloseTab->Click += gcnew EventHandler(this, &MainForm::OnCloseTabClick);

            btnReopenTab = gcnew Button();
            btnReopenTab->Text = L"Reopen (0)";
            btnReopenTab->BackColor = Color::FromArgb(38, 32, 64);
            btnReopenTab->ForeColor = Color::FromArgb(196, 181, 253);
            btnReopenTab->FlatStyle = FlatStyle::Flat;
            btnReopenTab->FlatAppearance->BorderSize = 0;
            btnReopenTab->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            btnReopenTab->Location = Point(1034, 9);
            btnReopenTab->Size = Drawing::Size(114, 32);
            btnReopenTab->Cursor = Cursors::Hand;
            btnReopenTab->Click += gcnew EventHandler(this, &MainForm::OnReopenTabClick);

            tabStripCard->Controls->AddRange(gcnew array<Control^>{ tabFlowPanel, btnNewTab, btnCloseTab, btnReopenTab });

            Panel^ omniCard = gcnew Panel();
            omniCard->Location = Point(20, 74);
            omniCard->Size = Drawing::Size(1162, 96);
            omniCard->BackColor = Color::FromArgb(18, 22, 33);
            omniCard->Paint += gcnew PaintEventHandler(this, &MainForm::OnGlassCardPaint);

            btnBack = gcnew Button();
            btnBack->Text = L"<";
            btnBack->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            btnBack->Location = Point(14, 12);
            btnBack->Size = Drawing::Size(40, 34);
            btnBack->FlatStyle = FlatStyle::Flat;
            btnBack->FlatAppearance->BorderSize = 0;
            btnBack->BackColor = bgInput;
            btnBack->ForeColor = accentCyan;
            btnBack->Cursor = Cursors::Hand;
            btnBack->Click += gcnew EventHandler(this, &MainForm::OnBackClick);

            btnForward = gcnew Button();
            btnForward->Text = L">";
            btnForward->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            btnForward->Location = Point(60, 12);
            btnForward->Size = Drawing::Size(40, 34);
            btnForward->FlatStyle = FlatStyle::Flat;
            btnForward->FlatAppearance->BorderSize = 0;
            btnForward->BackColor = bgInput;
            btnForward->ForeColor = accentCyan;
            btnForward->Cursor = Cursors::Hand;
            btnForward->Click += gcnew EventHandler(this, &MainForm::OnForwardClick);

            txtTitle = gcnew TextBox();
            txtTitle->Location = Point(112, 16);
            txtTitle->Size = Drawing::Size(220, 26);
            txtTitle->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 10);
            txtTitle->BackColor = bgInput;
            txtTitle->ForeColor = textPrimary;
            txtTitle->BorderStyle = BorderStyle::FixedSingle;

            txtUrl = gcnew TextBox();
            txtUrl->Location = Point(342, 16);
            txtUrl->Size = Drawing::Size(570, 26);
            txtUrl->Font = gcnew Drawing::Font(L"Segoe UI", 10);
            txtUrl->BackColor = bgInput;
            txtUrl->ForeColor = accentCyan;
            txtUrl->BorderStyle = BorderStyle::FixedSingle;

            btnBookmark = gcnew Button();
            btnBookmark->Text = L"Bookmark";
            btnBookmark->BackColor = bgInput;
            btnBookmark->ForeColor = accentAmber;
            btnBookmark->FlatStyle = FlatStyle::Flat;
            btnBookmark->FlatAppearance->BorderSize = 0;
            btnBookmark->Font = gcnew Drawing::Font(L"Segoe UI", 9, FontStyle::Bold);
            btnBookmark->Location = Point(922, 12);
            btnBookmark->Size = Drawing::Size(102, 34);
            btnBookmark->Cursor = Cursors::Hand;
            btnBookmark->Click += gcnew EventHandler(this, &MainForm::OnToggleBookmarkClick);

            btnGo = gcnew Button();
            btnGo->Text = L"Navigate";
            btnGo->BackColor = accentViolet;
            btnGo->ForeColor = Color::White;
            btnGo->FlatStyle = FlatStyle::Flat;
            btnGo->FlatAppearance->BorderSize = 0;
            btnGo->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
            btnGo->Location = Point(1032, 12);
            btnGo->Size = Drawing::Size(114, 34);
            btnGo->Cursor = Cursors::Hand;
            btnGo->Click += gcnew EventHandler(this, &MainForm::OnGoClick);

            Label^ lblBmkTag = gcnew Label();
            lblBmkTag->Text = L"BST BOOKMARKS:";
            lblBmkTag->BackColor = Color::FromArgb(18, 22, 33);
            lblBmkTag->ForeColor = textMuted;
            lblBmkTag->Font = gcnew Drawing::Font(L"Segoe UI", 8, FontStyle::Bold);
            lblBmkTag->Location = Point(16, 59);
            lblBmkTag->AutoSize = true;

            bookmarkFlowPanel = gcnew FlowLayoutPanel();
            bookmarkFlowPanel->Location = Point(125, 53);
            bookmarkFlowPanel->Size = Drawing::Size(1020, 32);
            bookmarkFlowPanel->BackColor = Color::FromArgb(18, 22, 33);
            bookmarkFlowPanel->WrapContents = false;
            bookmarkFlowPanel->AutoScroll = true;

            omniCard->Controls->AddRange(gcnew array<Control^>{ btnBack, btnForward, txtTitle, txtUrl, btnBookmark, btnGo, lblBmkTag, bookmarkFlowPanel });Panel^ heroCard = gcnew Panel();
            heroCard->Location = Point(20, 182);
            heroCard->Size = Drawing::Size(760, 145);
            heroCard->BackColor = Color::FromArgb(28, 35, 70);
            heroCard->Paint += gcnew PaintEventHandler(this, &MainForm::OnAuroraHeroPaint);

            lblTabBadge = gcnew Label();
            lblTabBadge->BackColor = Color::FromArgb(34, 35, 75);
            lblTabBadge->ForeColor = accentEmerald;
            lblTabBadge->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            lblTabBadge->Location = Point(22, 16);
            lblTabBadge->AutoSize = true;

            lblTitle = gcnew Label();
            lblTitle->BackColor = Color::FromArgb(32, 35, 73);
            lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 20, FontStyle::Bold);
            lblTitle->ForeColor = textPrimary;
            lblTitle->Location = Point(20, 42);
            lblTitle->Size = Drawing::Size(715, 38);

            lblUrl = gcnew Label();
            lblUrl->BackColor = Color::FromArgb(29, 36, 70);
            lblUrl->ForeColor = accentCyan;
            lblUrl->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 10.5f);
            lblUrl->Location = Point(22, 84);
            lblUrl->Size = Drawing::Size(715, 22);

            lblTime = gcnew Label();
            lblTime->BackColor = Color::FromArgb(27, 36, 68);
            lblTime->ForeColor = textMuted;
            lblTime->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f);
            lblTime->Location = Point(22, 110);
            lblTime->Size = Drawing::Size(715, 20);

            heroCard->Controls->AddRange(gcnew array<Control^>{ lblTabBadge, lblTitle, lblUrl, lblTime });

            Panel^ histCard = gcnew Panel();
            histCard->Location = Point(20, 340);
            histCard->Size = Drawing::Size(760, 336);
            histCard->BackColor = Color::FromArgb(18, 22, 33);
            histCard->Paint += gcnew PaintEventHandler(this, &MainForm::OnGlassCardPaint);

            Label^ lblHist = gcnew Label();
            lblHist->Text = L"Browsing History (Double-Click Row to Revisit)";
            lblHist->BackColor = Color::FromArgb(18, 22, 33);
            lblHist->Font = gcnew Drawing::Font(L"Segoe UI", 10.5f, FontStyle::Bold);
            lblHist->ForeColor = textPrimary;
            lblHist->Location = Point(20, 16);
            lblHist->AutoSize = true;

            lblHistCount = gcnew Label();
            lblHistCount->BackColor = Color::FromArgb(28, 42, 62);
            lblHistCount->ForeColor = accentCyan;
            lblHistCount->Font = gcnew Drawing::Font(L"Segoe UI", 8, FontStyle::Bold);
            lblHistCount->Location = Point(352, 18);
            lblHistCount->AutoSize = true;
            lblHistCount->Padding = System::Windows::Forms::Padding(6, 2, 6, 2);

            txtSearch = gcnew TextBox();
            txtSearch->Location = Point(435, 15);
            txtSearch->Size = Drawing::Size(145, 25);
            txtSearch->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            txtSearch->BackColor = bgInput;
            txtSearch->ForeColor = textPrimary;
            txtSearch->BorderStyle = BorderStyle::FixedSingle;
            txtSearch->TextChanged += gcnew EventHandler(this, &MainForm::OnSearchChanged);

            btnExport = gcnew Button();
            btnExport->Text = L"Export CSV";
            btnExport->BackColor = Color::FromArgb(22, 58, 52);
            btnExport->ForeColor = accentEmerald;
            btnExport->FlatStyle = FlatStyle::Flat;
            btnExport->FlatAppearance->BorderSize = 0;
            btnExport->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            btnExport->Location = Point(588, 14);
            btnExport->Size = Drawing::Size(82, 27);
            btnExport->Cursor = Cursors::Hand;
            btnExport->Click += gcnew EventHandler(this, &MainForm::OnExportClick);

            btnClear = gcnew Button();
            btnClear->Text = L"Clear";
            btnClear->BackColor = accentRose;
            btnClear->ForeColor = Color::White;
            btnClear->FlatStyle = FlatStyle::Flat;
            btnClear->FlatAppearance->BorderSize = 0;
            btnClear->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            btnClear->Location = Point(676, 14);
            btnClear->Size = Drawing::Size(64, 27);
            btnClear->Cursor = Cursors::Hand;
            btnClear->Click += gcnew EventHandler(this, &MainForm::OnClearClick);

            dgvHistory = gcnew DataGridView();
            dgvHistory->Location = Point(20, 52);
            dgvHistory->Size = Drawing::Size(720, 266);
            dgvHistory->AllowUserToAddRows = false;
            dgvHistory->ReadOnly = true;
            dgvHistory->RowHeadersVisible = false;
            dgvHistory->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvHistory->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvHistory->BackgroundColor = Color::FromArgb(16, 19, 29);
            dgvHistory->BorderStyle = BorderStyle::None;
            dgvHistory->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
            dgvHistory->GridColor = Color::FromArgb(32, 39, 58);
            dgvHistory->EnableHeadersVisualStyles = false;
            dgvHistory->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;
            dgvHistory->ColumnHeadersDefaultCellStyle->BackColor = bgInput;
            dgvHistory->ColumnHeadersDefaultCellStyle->ForeColor = accentCyan;
            dgvHistory->ColumnHeadersDefaultCellStyle->Font = gcnew Drawing::Font(L"Segoe UI", 8.8f, FontStyle::Bold);
            dgvHistory->ColumnHeadersHeight = 32;
            dgvHistory->DefaultCellStyle->BackColor = Color::FromArgb(16, 19, 29);
            dgvHistory->DefaultCellStyle->ForeColor = textPrimary;
            dgvHistory->DefaultCellStyle->SelectionBackColor = Color::FromArgb(46, 42, 85);
            dgvHistory->DefaultCellStyle->SelectionForeColor = Color::White;
            dgvHistory->RowTemplate->Height = 30;
            dgvHistory->Columns->Add(L"Title", L"Page Title");
            dgvHistory->Columns->Add(L"Url", L"URL");
            dgvHistory->Columns->Add(L"Tab", L"Tab");
            dgvHistory->Columns->Add(L"Time", L"Timestamp");
            dgvHistory->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::OnHistoryDoubleClick);

            histCard->Controls->AddRange(gcnew array<Control^>{ lblHist, lblHistCount, txtSearch, btnExport, btnClear, dgvHistory });

            Panel^ sideCard = gcnew Panel();
            sideCard->Location = Point(796, 182);
            sideCard->Size = Drawing::Size(386, 494);
            sideCard->BackColor = Color::FromArgb(18, 22, 33);
            sideCard->Paint += gcnew PaintEventHandler(this, &MainForm::OnGlassCardPaint);

            Label^ lblBackTitle = gcnew Label();
            lblBackTitle->Text = L"BACK STACK (ACTIVE TAB)";
            lblBackTitle->BackColor = Color::FromArgb(18, 22, 33);
            lblBackTitle->Font = gcnew Drawing::Font(L"Segoe UI", 9, FontStyle::Bold);
            lblBackTitle->ForeColor = accentCyan;
            lblBackTitle->Location = Point(18, 16);
            lblBackTitle->AutoSize = true;

            lblBackBadge = gcnew Label();
            lblBackBadge->BackColor = Color::FromArgb(24, 52, 74);
            lblBackBadge->ForeColor = accentCyan;
            lblBackBadge->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            lblBackBadge->Location = Point(326, 14);
            lblBackBadge->AutoSize = true;
            lblBackBadge->Padding = System::Windows::Forms::Padding(7, 2, 7, 2);

            listBack = gcnew ListBox();
            listBack->Location = Point(16, 42);
            listBack->Size = Drawing::Size(354, 192);
            listBack->BackColor = Color::FromArgb(16, 19, 29);
            listBack->BorderStyle = BorderStyle::None;
            listBack->DrawMode = DrawMode::OwnerDrawFixed;
            listBack->ItemHeight = 34;
            listBack->DrawItem += gcnew DrawItemEventHandler(this, &MainForm::OnStackItemDraw);

            Label^ lblForwardTitle = gcnew Label();
            lblForwardTitle->Text = L"FORWARD STACK (ACTIVE TAB)";
            lblForwardTitle->BackColor = Color::FromArgb(18, 22, 33);
            lblForwardTitle->Font = gcnew Drawing::Font(L"Segoe UI", 9, FontStyle::Bold);
            lblForwardTitle->ForeColor = accentEmerald;
            lblForwardTitle->Location = Point(18, 250);
            lblForwardTitle->AutoSize = true;

            lblForwardBadge = gcnew Label();
            lblForwardBadge->BackColor = Color::FromArgb(20, 56, 48);
            lblForwardBadge->ForeColor = accentEmerald;
            lblForwardBadge->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            lblForwardBadge->Location = Point(326, 248);
            lblForwardBadge->AutoSize = true;
            lblForwardBadge->Padding = System::Windows::Forms::Padding(7, 2, 7, 2);

            listForward = gcnew ListBox();
            listForward->Location = Point(16, 276);
            listForward->Size = Drawing::Size(354, 200);
            listForward->BackColor = Color::FromArgb(16, 19, 29);
            listForward->BorderStyle = BorderStyle::None;
            listForward->DrawMode = DrawMode::OwnerDrawFixed;
            listForward->ItemHeight = 34;
            listForward->DrawItem += gcnew DrawItemEventHandler(this, &MainForm::OnStackItemDraw);

            sideCard->Controls->AddRange(gcnew array<Control^>{ lblBackTitle, lblBackBadge, listBack, lblForwardTitle, lblForwardBadge, listForward });

            Panel^ statusCard = gcnew Panel();
            statusCard->Location = Point(20, 686);
            statusCard->Size = Drawing::Size(1162, 34);
            statusCard->BackColor = Color::FromArgb(16, 20, 30);
            statusCard->Paint += gcnew PaintEventHandler(this, &MainForm::OnGlassCardPaint);

            lblTelemetryNodes = gcnew Label();
            lblTelemetryNodes->BackColor = Color::FromArgb(16, 20, 30);
            lblTelemetryNodes->ForeColor = accentCyan;
            lblTelemetryNodes->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            lblTelemetryNodes->Location = Point(18, 9);
            lblTelemetryNodes->AutoSize = true;

            lblTelemetryOp = gcnew Label();
            lblTelemetryOp->BackColor = Color::FromArgb(16, 20, 30);
            lblTelemetryOp->ForeColor = textMuted;
            lblTelemetryOp->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f);
            lblTelemetryOp->Location = Point(240, 9);
            lblTelemetryOp->AutoSize = true;

            lblTelemetryBigO = gcnew Label();
            lblTelemetryBigO->BackColor = Color::FromArgb(16, 20, 30);
            lblTelemetryBigO->ForeColor = accentEmerald;
            lblTelemetryBigO->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
            lblTelemetryBigO->Location = Point(940, 9);
            lblTelemetryBigO->AutoSize = true;

            statusCard->Controls->AddRange(gcnew array<Control^>{ lblTelemetryNodes, lblTelemetryOp, lblTelemetryBigO });

            this->Controls->AddRange(gcnew array<Control^>{ tabStripCard, omniCard, heroCard, histCard, sideCard, statusCard });
        }void updateScreen() {
            tabFlowPanel->Controls->Clear();
            BrowserTab* currTab = engine->tabHead;
            while (currTab != nullptr) {
                Button^ tBtn = gcnew Button();
                bool isActive = (currTab == engine->activeTab);
                String^ titlePreview = currTab->hasPage ? marshal_as<String^>(currTab->current.title) : L"New Tab";
                if (titlePreview->Length > 14) titlePreview = titlePreview->Substring(0, 14) + L"..";
                tBtn->Text = marshal_as<String^>(currTab->name) + L" | " + titlePreview;
                tBtn->Tag = currTab->id;
                tBtn->Size = Drawing::Size(165, 30);
                tBtn->FlatStyle = FlatStyle::Flat;
                tBtn->FlatAppearance->BorderSize = isActive ? 1 : 0;
                tBtn->FlatAppearance->BorderColor = Color::FromArgb(99, 102, 241);
                tBtn->BackColor = isActive ? Color::FromArgb(37, 43, 68) : Color::FromArgb(24, 29, 44);
                tBtn->ForeColor = isActive ? Color::White : Color::FromArgb(148, 163, 184);
                tBtn->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, isActive ? FontStyle::Bold : FontStyle::Regular);
                tBtn->Cursor = Cursors::Hand;
                tBtn->Click += gcnew EventHandler(this, &MainForm::OnTabPillClick);
                tabFlowPanel->Controls->Add(tBtn);
                currTab = currTab->next;
            }

            btnCloseTab->Enabled = (engine->tabCount > 1);
            btnReopenTab->Enabled = !engine->closedTabs.isEmpty();
            btnReopenTab->Text = L"Reopen (" + engine->closedTabs.getSize() + L")";

            bookmarkFlowPanel->Controls->Clear();
            std::vector<std::pair<std::string, std::string>> bmkList = engine->bookmarks.getSortedBookmarks();
            for (size_t i = 0; i < bmkList.size(); i++) {
                Button^ bBtn = gcnew Button();
                bBtn->Text = marshal_as<String^>(bmkList[i].first);
                bBtn->Tag = marshal_as<String^>(bmkList[i].second);
                bBtn->AutoSize = true;
                bBtn->Height = 26;
                bBtn->FlatStyle = FlatStyle::Flat;
                bBtn->FlatAppearance->BorderSize = 0;
                bBtn->BackColor = Color::FromArgb(28, 35, 52);
                bBtn->ForeColor = Color::FromArgb(226, 232, 240);
                bBtn->Font = gcnew Drawing::Font(L"Segoe UI", 8.2f, FontStyle::Bold);
                bBtn->Cursor = Cursors::Hand;
                bBtn->Click += gcnew EventHandler(this, &MainForm::OnBookmarkItemClick);
                bookmarkFlowPanel->Controls->Add(bBtn);
            }

            if (engine->activeTab && engine->activeTab->hasPage) {
                BrowserTab* tab = engine->activeTab;
                lblTabBadge->Text = L"ACTIVE VIEWPORT  •  " + marshal_as<String^>(tab->name)->ToUpper();
                lblTitle->Text = marshal_as<String^>(tab->current.title);
                lblUrl->Text = marshal_as<String^>(tab->current.url);
                lblTime->Text = L"Visited at: " + marshal_as<String^>(tab->current.timeStr);
                txtTitle->Text = lblTitle->Text;
                txtUrl->Text = lblUrl->Text;

                bool isStarred = engine->bookmarks.isUrlBookmarked(tab->current.url);
                btnBookmark->Text = isStarred ? L"Bookmarked" : L"+ Bookmark";
                btnBookmark->BackColor = isStarred ? Color::FromArgb(62, 48, 22) : Color::FromArgb(26, 31, 46);

                btnBack->Enabled = !tab->backStack.isEmpty();
                btnForward->Enabled = !tab->forwardStack.isEmpty();

                lblBackBadge->Text = tab->backStack.getSize().ToString();
                listBack->Items->Clear();
                std::vector<Page> bList = tab->backStack.toVector();
                for (size_t i = 0; i < bList.size(); i++) {
                    listBack->Items->Add(marshal_as<String^>(bList[i].title + "  (" + bList[i].url + ")"));
                }

                lblForwardBadge->Text = tab->forwardStack.getSize().ToString();
                listForward->Items->Clear();
                std::vector<Page> fList = tab->forwardStack.toVector();
                for (size_t i = 0; i < fList.size(); i++) {
                    listForward->Items->Add(marshal_as<String^>(fList[i].title + "  (" + fList[i].url + ")"));
                }
            }

            loadHistoryTable();

            lblTelemetryNodes->Text = L"Heap Nodes Allocated: " + engine->getTotalHeapNodes().ToString();
            lblTelemetryOp->Text = L"Last Action: " + marshal_as<String^>(engine->lastOperation);
            lblTelemetryBigO->Text = L"Time Complexity: " + marshal_as<String^>(engine->lastComplexity);
        }

        void loadHistoryTable() {
            dgvHistory->Rows->Clear();
            std::string query = marshal_as<std::string>(txtSearch->Text);
            std::vector<Page> rows = engine->history.search(query);
            lblHistCount->Text = rows.size().ToString() + L" records";
            for (size_t i = 0; i < rows.size(); i++) {
                dgvHistory->Rows->Add(
                    marshal_as<String^>(rows[i].title),
                    marshal_as<String^>(rows[i].url),
                    marshal_as<String^>(rows[i].tabName),
                    marshal_as<String^>(rows[i].timeStr)
                );
            }
        }

        void OnTabPillClick(Object^ sender, EventArgs^ e) {
            Button^ btn = safe_cast<Button^>(sender);
            int id = safe_cast<int>(btn->Tag);
            engine->switchTab(id);
            updateScreen();
        }

        void OnNewTabClick(Object^ sender, EventArgs^ e) {
            engine->createNewTab("https://www.google.com", "Google");
            updateScreen();
        }

        void OnCloseTabClick(Object^ sender, EventArgs^ e) {
            if (engine->closeActiveTab()) updateScreen();
        }

        void OnReopenTabClick(Object^ sender, EventArgs^ e) {
            if (engine->reopenClosedTab()) updateScreen();
        }

        void OnBookmarkItemClick(Object^ sender, EventArgs^ e) {
            Button^ btn = safe_cast<Button^>(sender);
            std::string title = marshal_as<std::string>(btn->Text);
            std::string url = marshal_as<std::string>(safe_cast<String^>(btn->Tag));
            engine->openPageInActiveTab(url, title);
            updateScreen();
        }

        void OnToggleBookmarkClick(Object^ sender, EventArgs^ e) {
            engine->toggleBookmarkCurrent();
            updateScreen();
        }

        void OnGoClick(Object^ sender, EventArgs^ e) {
            std::string t = marshal_as<std::string>(txtTitle->Text->Trim());
            std::string u = marshal_as<std::string>(txtUrl->Text->Trim());
            if (t.empty() || u.empty()) {
                MessageBox::Show(L"Please enter both Page Title and URL.", L"Input Required");
                return;
            }
            if (u.find("http://") != 0 && u.find("https://") != 0) {
                u = "https://" + u;
            }
            engine->openPageInActiveTab(u, t);
            updateScreen();
        }

        void OnBackClick(Object^ sender, EventArgs^ e) {
            if (engine->goBack()) updateScreen();
        }

        void OnForwardClick(Object^ sender, EventArgs^ e) {
            if (engine->goForward()) updateScreen();
        }

        void OnSearchChanged(Object^ sender, EventArgs^ e) {
            loadHistoryTable();
        }

        void OnHistoryDoubleClick(Object^ sender, DataGridViewCellEventArgs^ e) {
            if (e->RowIndex < 0) return;
            String^ titleStr = dgvHistory->Rows[e->RowIndex]->Cells[0]->Value->ToString();
            String^ urlStr = dgvHistory->Rows[e->RowIndex]->Cells[1]->Value->ToString();
            engine->openPageInActiveTab(marshal_as<std::string>(urlStr), marshal_as<std::string>(titleStr));
            updateScreen();
        }

        void OnExportClick(Object^ sender, EventArgs^ e) {
            if (engine->history.exportToCSV("BrowsingHistory_Export.csv")) {
                MessageBox::Show(L"History exported successfully to BrowsingHistory_Export.csv in your project folder!", L"CSV Export Complete");
            }
            else {
                MessageBox::Show(L"Failed to export CSV file.", L"Export Error");
            }
        }

        void OnClearClick(Object^ sender, EventArgs^ e) {
            engine->history.clearAll();
            engine->lastOperation = "Cleared Browsing History Doubly Linked List";
            engine->lastComplexity = "O(n)";
            updateScreen();
        }
    };
}