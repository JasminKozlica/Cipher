#include <windows.h>
#include <stdio.h>
#include "cipher.h"
#include <stdlib.h>

#define ID_ENCRYPT_BTN 1
#define ID_DECRYPT_BTN 2
#define ID_TEXT_INPUT  3
#define ID_KEY_INPUT   4
#define ID_RESULT_OUT  5

//Main variables for interface elements
HWND hTextIN, hKeyIN, hTextOut;

//Event function( clicks,close windows)
LRESULT CALLBACK WindowProcedure(HWND hWnd,UINT msg,WPARAM wp, LPARAM lp){
    switch (msg) {
        case WM_CREATE:
        //Text field and label
        CreateWindow("Static","Enter text:",WS_VISIBLE|WS_CHILD,20, 20, 100, 20, hWnd, NULL, NULL, NULL );
        hTextIN=CreateWindow("Edit","",WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 20, 45, 340, 25, hWnd, (HMENU)ID_TEXT_INPUT, NULL, NULL);
        //key field and label
        CreateWindow("Static", "Key:", WS_VISIBLE | WS_CHILD, 20, 80, 100, 20, hWnd, NULL, NULL, NULL);
        hKeyIN = CreateWindow("Edit", "",WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 20, 105, 100, 25, hWnd, (HMENU)ID_KEY_INPUT, NULL,NULL);
        //Buttons
        CreateWindow("Button","Encrypt", WS_VISIBLE | WS_CHILD , 20,150, 80, 30, hWnd, (HMENU)ID_ENCRYPT_BTN,NULL, NULL);
        CreateWindow("Button", "Decrypt", WS_VISIBLE | WS_CHILD, 110, 150, 80, 30, hWnd, (HMENU)ID_DECRYPT_BTN, NULL, NULL);
        //Result field
        CreateWindow("Static", "Result:",WS_VISIBLE | WS_CHILD,20, 200, 100,20, hWnd, NULL ,NULL, NULL );
        hTextOut = CreateWindow("Edit", "",WS_VISIBLE | WS_CHILD | WS_BORDER | ES_READONLY | ES_AUTOHSCROLL, 20, 225, 340, 25, hWnd, (HMENU)ID_RESULT_OUT,NULL ,NULL);
        break;

        case WM_COMMAND:
            if(LOWORD(wp) == ID_ENCRYPT_BTN || LOWORD(wp) == ID_DECRYPT_BTN ){
               char text[256], keyStr[10];
               GetWindowText(hTextIN, text, 256);
               GetWindowText(hKeyIN, keyStr, 10);
               int key = atoi(keyStr);
               
               if (LOWORD(wp) == ID_ENCRYPT_BTN){
                    j_encrypt(text, key);
               } else {
                    j_decrypt(text, key);
               }
               SetWindowText(hTextOut, text);
            }
        break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

            default:
            return DefWindowProc(hWnd, msg , wp, lp);

    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst,LPSTR args, int ncmdshow) {
    WNDCLASS wc = {0};
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hInstance = hInst;
    wc.lpszClassName = "myWindowClass";
    wc.lpfnWndProc = WindowProcedure;

    if(!RegisterClass(&wc)) return -1;

    CreateWindow("myWindowClass", "Encrypt - Decrypt C", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100,100,400,350,NULL,NULL,hInst,NULL);

    MSG msg = {0};
    while (GetMessage(&msg, NULL , 0,0)){
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
