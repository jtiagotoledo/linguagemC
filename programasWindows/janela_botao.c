#include <windows.h>
#include <commctrl.h>
#include "cpf.h"

#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#define ID_BOTAO 1
#define ID_TEXTO 2

HWND hCaixaTexto;
char textoDigitado[20];

void CliqueBotao(HWND hwnd){
    GetWindowText(hCaixaTexto,textoDigitado,sizeof(textoDigitado));
    if(validarCpf(textoDigitado)){
        MessageBox(hwnd, "O CPF informado e valido!", "Resultado", MB_OK | MB_ICONINFORMATION);
    }else{
        MessageBox(hwnd, "Cpf invalido!\nUse o formato: 123.456.789-00", "Erro", MB_OK | MB_ICONERROR);
    }
}

LRESULT CALLBACK ProcedimentoJanela(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:

            HFONT hFonte = (HFONT)GetStockObject(DEFAULT_GUI_FONT);

            hCaixaTexto = CreateWindow(
                "EDIT",
                "",
                WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_CENTER,
                90,50,200,26,
                hwnd, 
                (HMENU)ID_TEXTO, 
                NULL, NULL
            );

            SendMessage(hCaixaTexto, WM_SETFONT, (WPARAM) hFonte, TRUE);
            SendMessageW(hCaixaTexto, EM_SETCUEBANNER, TRUE, (LPARAM)L"123.456.789-00");
            SendMessage(hCaixaTexto, EM_LIMITTEXT, 14, 0);

            
            CreateWindow(
                "BUTTON",
                "Clique Aqui",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                100,100,120,40,
                hwnd, 
                (HMENU)ID_BOTAO, 
                NULL, NULL
            );
            return 0;

        case WM_COMMAND:{
            if(LOWORD(wParam)==ID_BOTAO){
                CliqueBotao(hwnd);
            } 
            return 0;
        }

        case WM_DESTROY:
            PostQuitMessage(0); 
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char NOME_CLASSE[] = "ClasseJanelaBasica";

    WNDCLASS wc = {0};
    wc.lpfnWndProc   = ProcedimentoJanela;
    wc.hInstance     = hInstance;
    wc.lpszClassName = NOME_CLASSE;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        NOME_CLASSE,
        "Minha Primeira Janela Nativa",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 300, 
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}