#ifndef UNICODE
#define UNICODE
#endif

#define PI 3.141592653589793f

#include <windows.h>
#include <windowsx.h>
#include <math.h>

//Tamanho dos elos
float elo_A = 120.0f;
float elo_B = 90.0f;

//Angulo em radianos
float teta_A = 0.0f;  
float teta_B = 0.0f;

/*Declaração da função WindowProc
hwnd é uma alça para a janela.
uMsg é o código da mensagem. 
wParam e lParam contenha dados adicionais relativos à mensagem. */
extern "C" LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow)
{
    //Registrar a classe "window"
    const wchar_t CLASS_NAME[] = L"Kinematic Window";

    WNDCLASS wc = { };

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,                  //Estilo opcional da janela
        CLASS_NAME,         //Classe da janela
        L"KinemacticSim",   //Texto da janela
        WS_OVERLAPPEDWINDOW,//Estilo da janela(sinalizadores que definem parte da aparência de uma janela)

        //Tamanho e Posição
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        
        NULL,               //Defini janela pai ou proprietario para a janela. NULL = Janeça de lvl superior
        NULL,               //Menu
        hInstance,          //Manipulador de instancia
        NULL                //Dado de aplicação adicional(ponteiro para dados arbitrários do tipo void*)           
    );

    if(hwnd == NULL)
    {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);//Exibir janela

    MSG msg = { };
    /*Esta função remove a primeira mensagem do início da fila. 
    Se a fila estiver vazia, a função bloqueia até que outra mensagem seja enfileirada.*/
    while (GetMessage(&msg, NULL, 0, 0 ) > 0)
    {
        TranslateMessage(&msg); // Traduz as teclas pressionadas
        DispatchMessage(&msg); // Diz ao sistema operacional para chamar o procedimento de janela da janela que é o alvo da mensagem
    }

    return 0;
    
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_MOUSEMOVE:
    {
        int mouse_pos_x = GET_X_LPARAM(lParam);
        int mouse_pos_y = GET_Y_LPARAM(lParam);

        RECT rect;
        GetClientRect(hwnd, &rect);

        int width = rect.right - rect.left;
        int heigth = rect.bottom - rect.top;
        
        int pos0_line_x = width/2;
        int pos0_line_y = heigth/2;

        float cursor_x = mouse_pos_x - pos0_line_x;
        float cursor_y = pos0_line_y - mouse_pos_y;

        float dist = sqrt( (cursor_x*cursor_x) + (cursor_y*cursor_y) );
        float maxdist = elo_A + elo_B;
        
        if(dist > maxdist) dist = maxdist;
        //Cinematica inversa
        float cos_teta_B = ( (cursor_x*cursor_x) + (cursor_y*cursor_y) - (elo_A*elo_A) - (elo_B*elo_B) ) / ( 2*(elo_A*elo_B) );
        
        if (cos_teta_B > 1) cos_teta_B = 1;
        if (cos_teta_B < -1) cos_teta_B = -1;
        
        float rad_B = acos(cos_teta_B);
        
        float k_A = elo_A + elo_B * cos(rad_B);
        float k_B = elo_B * sin(rad_B);
        
        float rad_A = atan2(cursor_y, cursor_x) - atan2(k_B, k_A);

        float rad_Ato_deg = (rad_A * 180.0f) / PI;
        float rad_Bto_deg = (rad_B * 180.0f) / PI;
        
        if(rad_Ato_deg < -1) rad_Ato_deg = 0;
        if(rad_Ato_deg > 181) rad_Ato_deg = 180;

        if(rad_Bto_deg < -1) rad_Bto_deg = 0;
        if(rad_Bto_deg > 181) rad_Bto_deg = 180;

        teta_A = (rad_Ato_deg * PI) / 180.0f;
        teta_B = (rad_Bto_deg * PI) / 180.0f;

        InvalidateRect(hwnd, NULL, true); //Apagar Desenho
        break;
    }
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        
        HDC hdc = BeginPaint(hwnd, &ps);
        //Inicio da área de pintura.

        FillRect(hdc, &ps.rcPaint, (HBRUSH) (COLOR_WINDOW+1));
        
        RECT rect;
        GetClientRect(hwnd, &rect);

        int width = rect.right - rect.left;
        int heigth = rect.bottom - rect.top;

        int pos0_line_x = width/2;
        int pos0_line_y = heigth/2;
        
        int x_A = pos0_line_x + (int)(elo_A*cos(teta_A));
        int y_A = pos0_line_y - (int)(elo_A*sin(teta_A));

        int x_B = x_A + (int)(elo_B*cos(teta_A + teta_B));
        int y_B = y_A - (int)(elo_B*sin(teta_A + teta_B));

        HPEN pen = CreatePen(PS_SOLID, 4, RGB(0,0,0));
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        
        MoveToEx(hdc, pos0_line_x, pos0_line_y, NULL);

        LineTo(hdc, x_A, y_A);
        LineTo(hdc, x_B, y_B);

        SelectObject(hdc, oldPen);
        DeleteObject(pen);

        //Fim da área de pintura.
        EndPaint(hwnd, &ps);
        break;
        
    }

    
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    
    default:
        break;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}