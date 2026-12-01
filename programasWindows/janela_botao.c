#include <windows.h>

#define ID_BOTAO 1
#define ID_TEXTO 2

HWND hCaixaTexto;
char textoDigitado[100];

void CliqueBotao(HWND hwnd){
    GetWindowText(hCaixaTexto,textoDigitado,sizeof(textoDigitado));
    MessageBox(hwnd, textoDigitado, "Aviso", MB_OK);
}

LRESULT CALLBACK ProcedimentoJanela(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:

            hCaixaTexto = CreateWindow(
                "EDIT",
                "",
                WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
                90,50,200,28,
                hwnd, 
                (HMENU)ID_TEXTO, 
                NULL, NULL
            );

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