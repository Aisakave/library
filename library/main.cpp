#pragma execution_character_set("utf-8")
#include <graphics.h>
#include <iostream>
#include <windows.h>
#include <thread>
#include <atomic>
#include <chrono>
#include <string>
#include "database.h"

using namespace std;

B_Data bdata;
R_Data rdata;
bool isAdmin = false;
const wchar_t* ADMIN_BTN_TEXT_LOGIN = L"管理员登录";
const wchar_t* ADMIN_BTN_TEXT_LOGOUT = L"退出管理员";


std::atomic<unsigned long long> gLastActivityMs{ 0 };
unsigned long long nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

void markActivity() { gLastActivityMs = nowMs(); }

void setColor(WORD c) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (h != INVALID_HANDLE_VALUE) SetConsoleTextAttribute(h, c);
}

void printlnHeader(const std::string& s) {
    setColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    std::cout << s << std::endl;
    setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void printlnCmd(const std::string& s) {
    setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    std::cout << "  - " << s << std::endl;
    setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void printlnHint(const std::string& s) {
    setColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    std::cout << s << std::endl;
    setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void printlnError(const std::string& s) {
    setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
    std::cout << s << std::endl;
    setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

std::string cwd() {
    char buf[MAX_PATH]; GetCurrentDirectoryA(MAX_PATH, buf); return std::string(buf);
}

void printHelpScreen() {
    std::cout << "==============================================================\n";
    printlnHeader("[Library System / 图书管理系统]");
    std::cout << "cwd: " << cwd() << "\n";
    printlnHeader("Commands / 命令列表:");
    printlnCmd("AdminLogin: 管理员登录 (点击界面按钮或在GUI提示后输入密码)");
    printlnCmd("AddBook: 添加图书 (在控制台输入书名)");
    printlnCmd("ListBooks: 显示图书");
    printlnCmd("DelBook: 删除图书 (输入图书编号)");
    printlnCmd("AddReader: 添加读者 (输入姓名)");
    printlnCmd("ListReaders: 显示读者 (可输入编号查看详情)");
    printlnCmd("DelReader: 删除读者 (输入读者编号)");
    printlnCmd("Borrow: 借书 (输入读者编号 + 图书编号，限5本)");
    printlnCmd("Return: 还书 (输入读者编号 + 图书编号)");
    printlnCmd("Exit: 退出系统");
    printlnHeader("Usage / 基本操作指引:");
    printlnHint("- 先在图形界面点击对应按钮，随后在控制台按提示输入");
    printlnHint("- 输入格式: 整数编号用十进制；姓名不含空格");
    printlnHeader("Errors / 错误处理提示:");
    printlnError("- 无效编号: 会提示未找到图书/读者");
    printlnError("- 借书超过上限: 会提示已达最大借阅量");
    printlnError("- 借出中的图书: 会提示该书已被借出");
    printlnError("- 还未借该书: 会提示该读者未借此书");
    std::cout << "==============================================================\n";
}

void startIdleHintThread() {
    markActivity();
	// 用lambda来简单启动一个线程，定期检查用户活动
    std::thread([]() {
        const unsigned long long HINT_INTERVAL = 20000ULL; // 20s 无输入提示
        while (true) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5000));
            auto last = gLastActivityMs.load();
            if (last == 0) continue;
            if (nowMs() - last > HINT_INTERVAL) {
                printlnHint("[提示] 长时间未输入，参考命令与指引如下：");
                printHelpScreen();
                markActivity();
            }
        }
        }).detach();
}

void promptConsole(const wchar_t* msg) {
    MessageBoxW(GetHWnd(), msg, L"提示", MB_OK);
    HWND ch = GetConsoleWindow();
    if (ch) { ShowWindow(ch, SW_SHOW); SetForegroundWindow(ch); }
    printHelpScreen();
    markActivity();
}

/* ===== 按钮结构 ===== */
struct Button {
    int x1, y1, x2, y2;
    const wchar_t* text;
};

/* ===== 按钮 ===== */
Button btns[] = {
    {180, 90, 420, 130, L"管理员登录"},
    {180, 140, 420, 180, L"添加图书"},
    {180, 190, 420, 230, L"显示图书"},
    {180, 240, 420, 280, L"删除图书"},
    {180, 290, 420, 330, L"添加读者"},
    {180, 340, 420, 380, L"显示读者"},
    {180, 390, 420, 430, L"删除读者"},
    {180, 440, 420, 480, L"借书"},
    {180, 490, 420, 530, L"还书"},
    {180, 540, 420, 580, L"退出系统"}
};

/* ===== 画按钮 ===== */
void drawButton(Button b) {
    rectangle(b.x1, b.y1, b.x2, b.y2);
    outtextxy(
        (b.x1 + b.x2) / 2 - 40,
        (b.y1 + b.y2) / 2 - 10,
        b.text
    );
}

/* ===== 主界面 ===== */
void drawMenu() {
    cleardevice();
    settextstyle(30, 0, L"黑体");
    outtextxy(170, 40, L"图书管理系统");

    settextstyle(18, 0, L"黑体");
    for (int i = 0; i < 10; i++) {
        if (i == 0) {
            Button b = btns[i];
            b.text = isAdmin ? ADMIN_BTN_TEXT_LOGOUT : ADMIN_BTN_TEXT_LOGIN;
            drawButton(b);
        }
        else {
            drawButton(btns[i]);
        }
    }
}

/* ===== 判断点击 ===== */
int checkClick(int x, int y) {
    for (int i = 0; i < 10; i++) {
        if (x >= btns[i].x1 && x <= btns[i].x2 &&
            y >= btns[i].y1 && y <= btns[i].y2)
            return i;
    }
    return -1;
}

int main() {
    initgraph(600, 620);
    drawMenu();
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    printHelpScreen();
    startIdleHintThread();

    while (true) {
        MOUSEMSG msg = GetMouseMsg();

        if (msg.uMsg == WM_LBUTTONDOWN) {
            int id = checkClick(msg.x, msg.y);
            markActivity();

            if (id == 0) { // 管理员登录/退出
                if (!isAdmin) {
                    promptConsole(L"请在控制台输入管理员密码");
                    std::string pwd; std::cout << "请输入管理员密码："; std::cin >> pwd;
                    if (pwd == "admin123") { isAdmin = true; MessageBoxW(GetHWnd(), L"登录成功！", L"提示", MB_OK); }
                    else { MessageBoxW(GetHWnd(), L"密码错误！", L"提示", MB_OK); }
                    markActivity();
                }
                else {
                    isAdmin = false;
                    MessageBoxW(GetHWnd(), L"已退出管理员。", L"提示", MB_OK);
                    markActivity();
                }
            }
            else if (id == 1) { // 添加图书
                if (!isAdmin) { MessageBoxW(GetHWnd(), L"请先登录管理员", L"提示", MB_OK); }
                else {
                    char name[20];
                    cout << "请输入图书名：";
                    cin >> name;
                    bdata.addbook(name);
                    MessageBoxW(GetHWnd(), L"添加图书成功！", L"提示", MB_OK);
                }
            }
            else if (id == 2) { // 显示图书
                promptConsole(L"已在控制台输出图书列表");
                system("cls");
                bdata.show();
                system("pause");
                markActivity();
            }
            else if (id == 3) { // 删除图书
                if (!isAdmin) { MessageBoxW(GetHWnd(), L"请先登录管理员", L"提示", MB_OK); }
                else {
                    promptConsole(L"请在控制台输入要删除的图书编号");
                    int bid; cout << "请输入要删除的图书编号："; cin >> bid; bdata.delbook(bid);
                    MessageBoxW(GetHWnd(), L"删除图书完成（标记删除）", L"提示", MB_OK);
                    markActivity();
                }
            }
            else if (id == 4) { // 添加读者
                promptConsole(L"请在控制台输入读者姓名");
                char name[20];
                cout << "请输入读者姓名：";
                cin >> name;
                rdata.addreader(name);
                MessageBoxW(GetHWnd(), L"添加读者成功！", L"提示", MB_OK);
                markActivity();
            }
            else if (id == 5) { // 显示读者
                promptConsole(L"已在控制台输出读者列表，输入编号可查看详情");
                system("cls");
                rdata.show();
                cout << "输入读者编号查看详情(输入-1跳过)：";
                int rid; cin >> rid; if (rid != -1) { rdata.usershow(rid); system("pause"); }
                else { system("pause"); }
                markActivity();
            }
            else if (id == 6) { // 删除读者
                if (!isAdmin) { MessageBoxW(GetHWnd(), L"请先登录管理员", L"提示", MB_OK); }
                else {
                    promptConsole(L"请在控制台输入要删除的读者编号");
                    int rid; cout << "请输入要删除的读者编号："; cin >> rid; rdata.delreader(rid);
                    MessageBoxW(GetHWnd(), L"删除读者完成（标记删除）", L"提示", MB_OK);
                    markActivity();
                }
            }
            else if (id == 7) { // 借书
                promptConsole(L"请在控制台输入读者编号与图书编号");
                int bid;
                int rid;
                cout << "请输入读者编号："; cin >> rid;
                cout << "请输入要借的图书编号：";
                cin >> bid;
                Book* b = bdata.search(bid);
                Reader* r = rdata.search(rid);
                if (!b)
                    MessageBoxW(GetHWnd(), L"未找到该图书！", L"错误", MB_OK);
                else if (!r)
                    MessageBoxW(GetHWnd(), L"未找到该读者！", L"错误", MB_OK);
                else if (b->onshelf == 0)
                    MessageBoxW(GetHWnd(), L"该书已被借出！", L"提示", MB_OK);
                else if (r->borrowedCount() >= MAXBORROWED)
                    MessageBoxW(GetHWnd(), L"该读者已达最大借阅量！", L"提示", MB_OK);
                else {
                    if (r->borrow(b->id)) { b->borrow(); MessageBoxW(GetHWnd(), L"借书成功！", L"提示", MB_OK); }
                    else { MessageBoxW(GetHWnd(), L"借阅记录写入失败！", L"错误", MB_OK); }
                }
                markActivity();
            }
            else if (id == 8) { // 还书
                promptConsole(L"请在控制台输入读者编号与归还图书编号");
                int bid;
                int rid;
                cout << "请输入读者编号："; cin >> rid;
                cout << "请输入要归还的图书编号：";
                cin >> bid;
                Book* b = bdata.search(bid);
                Reader* r = rdata.search(rid);
                if (!b)
                    MessageBoxW(GetHWnd(), L"未找到该图书！", L"错误", MB_OK);
                else if (!r)
                    MessageBoxW(GetHWnd(), L"未找到该读者！", L"错误", MB_OK);
                else if (b->onshelf == 1)
                    MessageBoxW(GetHWnd(), L"该书已在架！", L"提示", MB_OK);
                else {
                    if (r->giveback(b->id)) { b->giveback(); MessageBoxW(GetHWnd(), L"还书成功！", L"提示", MB_OK); }
                    else { MessageBoxW(GetHWnd(), L"该读者未借此书！", L"提示", MB_OK); }
                }
                markActivity();
            }
            else if (id == 9) { // 退出
                break;
            }

            drawMenu();
        }
    }

    closegraph();
    return 0;
}
