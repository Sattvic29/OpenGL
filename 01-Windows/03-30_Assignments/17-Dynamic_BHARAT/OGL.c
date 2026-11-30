// header Files
#include <windows.h>
#include <stdio.h>
#include "OGL.h"
#include <stdlib.h>
#include <math.h>
#include <mmsystem.h>

//OpenGL header Files
#include <gl/GL.h>
#include <gl/glu.h>

//Link with openGL import library
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")
#pragma comment(lib, "winmm.lib")

//Macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// global variable declarations
HWND ghwnd = NULL;
HDC ghdc = NULL;
HGLRC ghrc = NULL;
BOOL bFullscreen = FALSE;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;
FILE* gpFile = NULL;
BOOL bActiveWindow = FALSE;
BOOL bEscapeKeyIsPressed = FALSE;

float fBPositionX = -4.5f;
float fBPositionY = 0.0f;
float fHPositionX = -3.5f;
float fHPositionY = 3.0f;
float fAPositionX = -3.5f;
float fAPositionY = -3.0f;
float fRPositionX = 3.5f;
float fRPositionY = 3.0f;
float fA2PositionX = 3.5f;
float fA2PositionY = -3.0f;
float fTPositionX = 4.5f;
float fTPositionY = 0.0f;

BOOL bBharatAnimationComplete = FALSE;

float fPlaneFormationProgress = 0.0f;
BOOL bPlaneFormationAnimationComplete = FALSE;

float fUpperPlanePositionX = -3.5f;
float fUpperPlanePositionY = 2.5f;

float fMiddlePlanePositionX = -3.5f;
float fMiddlePlanePositionY = 0.0f;

float fLowerPlanePositionX = -3.5f;
float fLowerPlanePositionY = -2.5f;

BOOL bLetterPainted[6] = { FALSE, FALSE, FALSE, FALSE, FALSE, FALSE };
float fLetterCenterX[6] = { -1.8f, -1.1f, -0.4f, 0.4f, 1.1f, 1.8f };

int iCurrentLetter = 0;

// entry point function
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	//function declarations
	int initialize(void);
	void render(void);
	void update(void);
	void uninitialize(void);

	// variable declarations
	WNDCLASSEX wndclass;
	HWND hwnd = NULL;
	MSG msg;
	TCHAR lpszAppName[] = TEXT("RTR7_SVN");
	BOOL bDone = FALSE;

	//create LogFile
	gpFile = fopen("Log.txt", "w");
	if (gpFile == NULL)
	{
		MessageBox(NULL, TEXT("Log File Creation Failed !!!"), TEXT("ERROR"), MB_OK);
		exit(0);
	}
	else
	{
		fprintf(gpFile, "Program Started Successfully!!!\n");
	}

	// code

	// WNDCLASSEX initialization
	wndclass.cbSize = sizeof(WNDCLASSEX);
	wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wndclass.cbClsExtra = 0;
	wndclass.cbWndExtra = 0;
	wndclass.lpfnWndProc = WndProc;
	wndclass.hInstance = hInstance;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndclass.lpszClassName = lpszAppName;
	wndclass.lpszMenuName = NULL;
	wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

	// Register above WNCLASS
	RegisterClassEx(&wndclass);

	//Centering
	int ScreenWidth = GetSystemMetrics(SM_CXSCREEN);
	int ScreenHeight = GetSystemMetrics(SM_CYSCREEN);

	// create the window
	hwnd = CreateWindowEx(WS_EX_APPWINDOW,
		lpszAppName,
		TEXT("Satvik Vijay Nagare"),
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
		ScreenWidth / 2 - WIN_WIDTH / 2,
		ScreenHeight / 2 - WIN_HEIGHT / 2,
		WIN_WIDTH,
		WIN_HEIGHT,
		NULL,
		NULL,
		hInstance,
		NULL);

	// Set global handle
	ghwnd = hwnd;

	int iResult = initialize();
	if (iResult != 0)
	{
		fprintf(gpFile, "SVN : Initialized Function Failed!!!\n");
		DestroyWindow(hwnd);
		hwnd = NULL;
	}
	else
	{
		fprintf(gpFile, "SVN : Initialized Function Succeded!!!\n");
	}

	PlaySound(TEXT("Bharat Ka Rehena Wala.wav"), NULL, SND_FILENAME | SND_ASYNC);

	// show window
	ShowWindow(hwnd, iCmdShow);

	// update the window to paint it's background
	UpdateWindow(hwnd);

	SetForegroundWindow(hwnd);
	SetFocus(hwnd);

	//game loop
	while (bDone == FALSE)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				bDone = TRUE;
			}
			else
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		else
		{
			if ((bActiveWindow == TRUE))
			{
				if (bEscapeKeyIsPressed == TRUE)
				{
					bDone = TRUE;
				}

				render();
				update();
			}
		}
	}

	//Uninitialize
	uninitialize();

	return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{

	// local function declarations
	void drawB(void);
	void drawH(void);
	void drawA(void);
	void drawR(void);
	void drawA2(void);
	void drawT(void);
	void resize(int, int);
	void uninitialize(void);
	void toggleFullscreen(void);

	// code
	switch (iMsg)
	{
	case WM_CREATE:
		memset(&wpPrev, 0, sizeof(WINDOWPLACEMENT));
		wpPrev.length = sizeof(WINDOWPLACEMENT);
		break;
	case WM_SETFOCUS:
		bActiveWindow = TRUE;
		break;
	case WM_KILLFOCUS:
		bActiveWindow = FALSE;
		break;
	case WM_SIZE:
		resize(LOWORD(lParam), HIWORD(lParam));
		break;
	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_ESCAPE:
			bEscapeKeyIsPressed = TRUE;
			break;
		default:
			break;
		}
		break;
	case WM_CHAR:
		switch (wParam)
		{
		case 'F':
		case'f':
			if (bFullscreen == FALSE)
			{
				toggleFullscreen();
				bFullscreen = TRUE;
			}
			else
			{
				toggleFullscreen();
				bFullscreen = FALSE;
			}
			break;
		default:
			break;
		}
		break;
	case WM_CLOSE:
		uninitialize();
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		break;
	}
	return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void toggleFullscreen(void)
{
	// code
	// Variable declaration
	MONITORINFO mi;

	if (bFullscreen == FALSE)
	{
		dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
		if (dwStyle & WS_OVERLAPPEDWINDOW)
		{
			memset(&mi, 0, sizeof(MONITORINFO));
			mi.cbSize = sizeof(MONITORINFO);
			// F = Flag
			if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
			{
				SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
				SetWindowPos(ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
			}
		}
		ShowCursor(FALSE);
	}
	else
	{
		SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPlacement(ghwnd, &wpPrev);
		SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
		ShowCursor(TRUE);
	}
}

int initialize(void)
{

	//function declarations
	void resize(int, int);

	//variable declarations
	PIXELFORMATDESCRIPTOR pfd;
	int iPixelFormatIndex;

	//code
	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cRedBits = 8;
	pfd.cGreenBits = 8;
	pfd.cBlueBits = 8;
	pfd.cAlphaBits = 8;

	ghdc = GetDC(ghwnd);
	if (ghdc == NULL)
	{
		return(-1);
	}

	iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);

	if (iPixelFormatIndex == 0)
	{
		return(-2);
	}

	if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		return(-3);
	}

	ghrc = wglCreateContext(ghdc);
	if (ghrc == NULL)
	{
		return(-4);
	}

	if (wglMakeCurrent(ghdc, ghrc) == FALSE)
	{
		return(-5);
	}

	//Choose screen clearing color as black
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	//Warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);

	return(0);
}

void resize(int width, int height)
{
	//code
	if (height <= 0)
		height = 1;

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glViewport(0, 0, (GLsizei)width, (GLsizei)height);

	//Perspective Projection
	gluPerspective(45.0f,
		(GLfloat)width / (GLfloat)height,
		0.1f,
		100.0f);
}

void drawMiddlePlane(void)
{
	//Wings
	glColor3f(0.5f, 0.56f, 0.63f);
	glBegin(GL_POLYGON);
	glVertex3f(0.2f, 0.08f, 0.0f);
	glVertex3f(-0.35f, 0.55f, 0.0f);
	glVertex3f(-0.55f, 0.55f, 0.0f);
	glVertex3f(-0.5f, 0.08f, 0.0f);
	glEnd();

	glBegin(GL_POLYGON);
	glVertex3f(0.2f, -0.08f, 0.0f);
	glVertex3f(-0.5f, -0.08f, 0.0f);
	glVertex3f(-0.55f, -0.55f, 0.0f);
	glVertex3f(-0.35f, -0.55f, 0.0f);
	glEnd();

	//Wing tips 
	glColor3f(1.0f, 0.6f, 0.2f);
	glBegin(GL_POLYGON);
	glVertex3f(-0.233f, 0.45f, 0.0f);
	glVertex3f(-0.35f, 0.55f, 0.0f);
	glVertex3f(-0.55f, 0.55f, 0.0f);
	glVertex3f(-0.54f, 0.45f, 0.0f);
	glEnd();

	glColor3f(0.07f, 0.6f, 0.15f);
	glBegin(GL_POLYGON);
	glVertex3f(-0.233f, -0.45f, 0.0f);
	glVertex3f(-0.54f, -0.45f, 0.0f);
	glVertex3f(-0.55f, -0.55f, 0.0f);
	glVertex3f(-0.35f, -0.55f, 0.0f);
	glEnd();

	//Tail
	glColor3f(0.42f, 0.48f, 0.55f);
	glBegin(GL_POLYGON);
	glVertex3f(-0.45f, 0.07f, 0.0f);
	glVertex3f(-0.65f, 0.28f, 0.0f);
	glVertex3f(-0.78f, 0.28f, 0.0f);
	glVertex3f(-0.72f, 0.07f, 0.0f);
	glEnd();

	glBegin(GL_POLYGON);
	glVertex3f(-0.45f, -0.07f, 0.0f);
	glVertex3f(-0.72f, -0.07f, 0.0f);
	glVertex3f(-0.78f, -0.28f, 0.0f);
	glVertex3f(-0.65f, -0.28f, 0.0f);
	glEnd();

	//Body 
	glColor3f(0.87f, 0.91f, 0.95f);
	glBegin(GL_POLYGON);
	glVertex3f(0.8f, 0.0f, 0.0f);
	glVertex3f(0.4f, 0.09f, 0.0f);
	glVertex3f(-0.7f, 0.07f, 0.0f);
	glVertex3f(-0.7f, 0.0f, 0.0f);
	glEnd();

	glColor3f(0.65f, 0.71f, 0.77f);
	glBegin(GL_POLYGON);
	glVertex3f(0.8f, 0.0f, 0.0f);
	glVertex3f(-0.7f, 0.0f, 0.0f);
	glVertex3f(-0.7f, -0.07f, 0.0f);
	glVertex3f(0.4f, -0.09f, 0.0f);
	glEnd();

	//Cockpit
	glColor3f(0.1f, 0.4f, 0.8f);
	glBegin(GL_POLYGON);
	glVertex3f(0.5f, 0.0f, 0.0f);
	glVertex3f(0.35f, 0.05f, 0.0f);
	glVertex3f(0.15f, 0.05f, 0.0f);
	glVertex3f(0.15f, -0.05f, 0.0f);
	glVertex3f(0.35f, -0.05f, 0.0f);
	glEnd();
}

void drawCircleFan(float fCenterX, float fCenterY, float fRadius)
{
	//variable declarations
	int i;
	float fAngle;

	//code
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(fCenterX, fCenterY, 0.0f);
	for (i = 0; i <= 32; i++)
	{
		fAngle = (2.0f * 3.1415f * (float)i) / 32.0f;
		glVertex3f(fCenterX + (fRadius * cosf(fAngle)), fCenterY + (fRadius * sinf(fAngle)), 0.0f);
	}
	glEnd();
}

void drawPlaneInsignia(void)
{
	//Upper Wing
	glColor3f(1.0f, 0.6f, 0.2f);
	drawCircleFan(-0.27f, 0.27f, 0.10f);
	glColor3f(1.0f, 1.0f, 1.0f);
	drawCircleFan(-0.27f, 0.27f, 0.067f);
	glColor3f(0.07f, 0.6f, 0.15f);
	drawCircleFan(-0.27f, 0.27f, 0.034f);

	//Lower Wing
	glColor3f(1.0f, 0.6f, 0.2f);
	drawCircleFan(-0.27f, -0.27f, 0.10f);
	glColor3f(1.0f, 1.0f, 1.0f);
	drawCircleFan(-0.27f, -0.27f, 0.067f);
	glColor3f(0.07f, 0.6f, 0.15f);
	drawCircleFan(-0.27f, -0.27f, 0.034f);
}

void saffron(void)
{
	if (bLetterPainted[iCurrentLetter] == TRUE)
	{
		glColor3f(1.0f, 0.6f, 0.2f);
	}
	else
	{
		glColor3f(0.7f, 0.7f, 0.7f);
	}
}

void white(void)
{
	if (bLetterPainted[iCurrentLetter] == TRUE)
	{
		glColor3f(1.0f, 1.0f, 1.0f);
	}
	else
	{
		glColor3f(0.7f, 0.7f, 0.7f);
	}
}

void green(void)
{
	if (bLetterPainted[iCurrentLetter] == TRUE)
	{
		glColor3f(0.0f, 1.0f, 0.0f);
	}
	else
	{
		glColor3f(0.7f, 0.7f, 0.7f);
	}
}

void drawB(void)
{
	//B - Broad and Balanced Letter
	glBegin(GL_LINES);

	//Left
	saffron();	glVertex3f(-0.3f, 0.6f, 0.0f);
	white();	glVertex3f(-0.3f, 0.0f, 0.0f);

	white();	glVertex3f(-0.3f, 0.0f, 0.0f);
	green();	glVertex3f(-0.3f, -0.6f, 0.0f);

	//Top
	saffron();	glVertex3f(-0.3f, 0.6f, 0.0f);
	saffron();	glVertex3f(0.1f, 0.6f, 0.0f);

	//Upper bowl
	saffron();	glVertex3f(0.1f, 0.6f, 0.0f);
	saffron();	glVertex3f(0.3f, 0.4f, 0.0f);

	saffron();	glVertex3f(0.3f, 0.4f, 0.0f);
	white();	glVertex3f(0.3f, 0.2f, 0.0f);

	white();	glVertex3f(0.3f, 0.2f, 0.0f);
	white();	glVertex3f(0.1f, 0.0f, 0.0f);

	//Middle
	white();	glVertex3f(-0.3f, 0.0f, 0.0f);
	white();	glVertex3f(0.1f, 0.0f, 0.0f);

	//Lower 
	white();	glVertex3f(0.1f, 0.0f, 0.0f);
	white();	glVertex3f(0.3f, -0.2f, 0.0f);

	white();	glVertex3f(0.3f, -0.2f, 0.0f);
	green();	glVertex3f(0.3f, -0.4f, 0.0f);

	green();	glVertex3f(0.3f, -0.4f, 0.0f);
	green();	glVertex3f(0.1f, -0.6f, 0.0f);

	//Bottom
	green();	glVertex3f(0.1f, -0.6f, 0.0f);
	green();	glVertex3f(-0.3f, -0.6f, 0.0f);

	glEnd();
}

void drawH(void)
{
	glBegin(GL_LINES);

	//Left
	saffron();	glVertex3f(-0.3f, 0.6f, 0.0f);
	white();	glVertex3f(-0.3f, 0.0f, 0.0f);

	white();	glVertex3f(-0.3f, 0.0f, 0.0f);
	green();	glVertex3f(-0.3f, -0.6f, 0.0f);

	//Right
	saffron();	glVertex3f(0.3f, 0.6f, 0.0f);
	white();	glVertex3f(0.3f, 0.0f, 0.0f);

	white();	glVertex3f(0.3f, 0.0f, 0.0f);
	green();	glVertex3f(0.3f, -0.6f, 0.0f);

	//Middle
	white();	glVertex3f(-0.3f, 0.0f, 0.0f);
	white();	glVertex3f(0.3f, 0.0f, 0.0f);

	glEnd();
}

void drawA(void)
{
	glBegin(GL_LINES);

	//Left
	saffron();	glVertex3f(0.0f, 0.6f, 0.0f);
	white();	glVertex3f(-0.175f, 0.0f, 0.0f);

	white();	glVertex3f(-0.175f, 0.0f, 0.0f);
	green();	glVertex3f(-0.35f, -0.6f, 0.0f);

	//Right
	saffron();	glVertex3f(0.0f, 0.6f, 0.0f);
	white();	glVertex3f(0.175f, 0.0f, 0.0f);

	white();	glVertex3f(0.175f, 0.0f, 0.0f);
	green();	glVertex3f(0.35f, -0.6f, 0.0f);

	//Middle
	white();	glVertex3f(-0.2f, 0.0f, 0.0f);
	white();	glVertex3f(0.2f, 0.0f, 0.0f);

	glEnd();
}

void drawR(void)
{
	glBegin(GL_LINES);

	//Left
	saffron();	glVertex3f(-0.3f, 0.6f, 0.0f);
	white();	glVertex3f(-0.3f, 0.0f, 0.0f);

	white();	glVertex3f(-0.3f, 0.0f, 0.0f);
	green();	glVertex3f(-0.3f, -0.6f, 0.0f);

	//Top
	saffron();	glVertex3f(-0.3f, 0.6f, 0.0f);
	saffron();	glVertex3f(0.1f, 0.6f, 0.0f);

	//Upper bowl
	saffron();	glVertex3f(0.1f, 0.6f, 0.0f);
	saffron();	glVertex3f(0.3f, 0.4f, 0.0f);

	saffron();	glVertex3f(0.3f, 0.4f, 0.0f);
	white();	glVertex3f(0.3f, 0.2f, 0.0f);

	white();	glVertex3f(0.3f, 0.2f, 0.0f);
	white();	glVertex3f(0.1f, 0.0f, 0.0f);

	//Middle
	white();	glVertex3f(-0.3f, 0.0f, 0.0f);
	white();	glVertex3f(0.1f, 0.0f, 0.0f);

	//Diagonal
	white();	glVertex3f(0.0f, 0.0f, 0.0f);
	green();	glVertex3f(0.35f, -0.6f, 0.0f);

	glEnd();
}

void drawA2(void)
{
	glBegin(GL_LINES);

	//Left
	saffron();	glVertex3f(0.0f, 0.6f, 0.0f);
	white();	glVertex3f(-0.175f, 0.0f, 0.0f);

	white();	glVertex3f(-0.175f, 0.0f, 0.0f);
	green();	glVertex3f(-0.35f, -0.6f, 0.0f);

	//Right
	saffron();	glVertex3f(0.0f, 0.6f, 0.0f);
	white();	glVertex3f(0.175f, 0.0f, 0.0f);

	white();	glVertex3f(0.175f, 0.0f, 0.0f);
	green();	glVertex3f(0.35f, -0.6f, 0.0f);

	//Middle=
	white();	glVertex3f(-0.2f, 0.0f, 0.0f);
	white();	glVertex3f(0.2f, 0.0f, 0.0f);

	glEnd();
}

void drawT(void)
{
	//T
	glBegin(GL_LINES);

	//Top
	saffron();	glVertex3f(-0.35f, 0.6f, 0.0f);
	saffron();	glVertex3f(0.35f, 0.6f, 0.0f);

	//Vertical
	saffron();	glVertex3f(0.0f, 0.6f, 0.0f);
	white();	glVertex3f(0.0f, 0.0f, 0.0f);

	white();	glVertex3f(0.0f, 0.0f, 0.0f);
	green();	glVertex3f(0.0f, -0.6f, 0.0f);

	glEnd();
}


void render(void)
{
	//code
	glClear(GL_COLOR_BUFFER_BIT);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	//Thick letter
	glLineWidth(14.0f);

	//B
	iCurrentLetter = 0;
	glLoadIdentity();
	glTranslatef(fBPositionX, fBPositionY, -4.0f);
	drawB();

	//H
	iCurrentLetter = 1;
	glLoadIdentity();
	glTranslatef(fHPositionX, fHPositionY, -4.0f);
	drawH();

	//First A
	iCurrentLetter = 2;
	glLoadIdentity();
	glTranslatef(fAPositionX, fAPositionY, -4.0f);
	drawA();

	//R
	iCurrentLetter = 3;
	glLoadIdentity();
	glTranslatef(fRPositionX, fRPositionY, -4.0f);
	drawR();

	//Second A
	iCurrentLetter = 4;
	glLoadIdentity();
	glTranslatef(fA2PositionX, fA2PositionY, -4.0f);
	drawA2();

	//T
	iCurrentLetter = 5;
	glLoadIdentity();
	glTranslatef(fTPositionX, fTPositionY, -4.0f);
	drawT();

	//Upper Aeroplane
	if (bBharatAnimationComplete == TRUE)
	{
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		glTranslatef(fUpperPlanePositionX, fUpperPlanePositionY, -4.0f);
		glScalef(0.5f, 0.5f, 0.5f);

		drawMiddlePlane();
		drawPlaneInsignia();
	}

	//Middle Aeroplane
	if (bBharatAnimationComplete == TRUE)
	{
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		glTranslatef(fMiddlePlanePositionX, fMiddlePlanePositionY, -4.0f);
		glScalef(0.5f, 0.5f, 0.5f);

		drawMiddlePlane();
		drawPlaneInsignia();
	}

	//Lower Aeroplane
	if (bBharatAnimationComplete == TRUE)
	{
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		glTranslatef(fLowerPlanePositionX, fLowerPlanePositionY, -4.0f);
		glScalef(0.5f, 0.5f, 0.5f);

		drawMiddlePlane();
		drawPlaneInsignia();
	}

	//Do double buffering
	SwapBuffers(ghdc);
}

void update(void)
{
	//variable declarations
	float fPlaneX;
	int i;

	//code
	//B
	if (fBPositionX < -1.8f)
	{
		fBPositionX = fBPositionX + 0.0006f;
	}
	if (fBPositionX >= -1.8f)
	{
		fBPositionX = -1.8f;
	}

	//H
	if (fBPositionX == -1.8f)
	{
		if (fHPositionX < -1.1f)
		{
			fHPositionX = fHPositionX + 0.0006f;
		}
		if (fHPositionX >= -1.1f)
		{
			fHPositionX = -1.1f;
		}

		if (fHPositionY > 0.0f)
		{
			fHPositionY = fHPositionY - 0.0006f;
		}
		if (fHPositionY <= 0.0f)
		{
			fHPositionY = 0.0f;
		}
	}

	//A
	if (fHPositionX == -1.1f && fHPositionY == 0.0f)
	{
		if (fAPositionX < -0.4f)
		{
			fAPositionX = fAPositionX + 0.0006f;
		}
		if (fAPositionX >= -0.4f)
		{
			fAPositionX = -0.4f;
		}

		if (fAPositionY < 0.0f)
		{
			fAPositionY = fAPositionY + 0.0006f;
		}
		if (fAPositionY >= 0.0f)
		{
			fAPositionY = 0.0f;
		}
	}

	//R
	if (fAPositionX == -0.4f && fAPositionY == 0.0f)
	{
		if (fRPositionX > 0.4f)
		{
			fRPositionX = fRPositionX - 0.0006f;
		}
		if (fRPositionX <= 0.4f)
		{
			fRPositionX = 0.4f;
		}

		if (fRPositionY > 0.0f)
		{
			fRPositionY = fRPositionY - 0.0006f;
		}
		if (fRPositionY <= 0.0f)
		{
			fRPositionY = 0.0f;
		}
	}

	//A2
	if (fRPositionX == 0.4f && fRPositionY == 0.0f)
	{
		if (fA2PositionX > 1.1f)
		{
			fA2PositionX = fA2PositionX - 0.0006f;
		}
		if (fA2PositionX <= 1.1f)
		{
			fA2PositionX = 1.1f;
		}

		if (fA2PositionY < 0.0f)
		{
			fA2PositionY = fA2PositionY + 0.0006f;
		}
		if (fA2PositionY >= 0.0f)
		{
			fA2PositionY = 0.0f;
		}
	}

	//T
	if (fA2PositionX == 1.1f && fA2PositionY == 0.0f)
	{
		if (fTPositionX > 1.8f)
		{
			fTPositionX = fTPositionX - 0.0006f;
		}
		if (fTPositionX <= 1.8f)
		{
			fTPositionX = 1.8f;
		}
	}

	//All letters animation
	if (fBPositionX == -1.8f &&
		fHPositionX == -1.1f &&
		fHPositionY == 0.0f &&
		fAPositionX == -0.4f &&
		fAPositionY == 0.0f &&
		fRPositionX == 0.4f &&
		fRPositionY == 0.0f &&
		fA2PositionX == 1.1f &&
		fA2PositionY == 0.0f &&
		fTPositionX == 1.8f)
	{
		bBharatAnimationComplete = TRUE;
	}

	//Aeroplane animation
	if (bBharatAnimationComplete == TRUE &&
		bPlaneFormationAnimationComplete == FALSE)
	{
		fPlaneFormationProgress = fPlaneFormationProgress + 0.0001f;

		if (fPlaneFormationProgress >= 1.0f)
		{
			fPlaneFormationProgress = 1.0f;
			bPlaneFormationAnimationComplete = TRUE;
		}

		fPlaneX = -3.5f + (7.5f * fPlaneFormationProgress);

		fUpperPlanePositionX = fPlaneX;
		fMiddlePlanePositionX = fPlaneX;
		fLowerPlanePositionX = fPlaneX;

		//Middle Plane
		fMiddlePlanePositionY = 0.0f;

		if (fPlaneX < -2.1f)
		{
			//Upper plane coming down from top-left
			fUpperPlanePositionY = 2.5f - (1.5f * (fPlaneX + 3.5f));
		}
		else if (fPlaneX <= 1.8f)
		{
			fUpperPlanePositionY = 0.4f;
		}
		else
		{
			//Upper plane going 
			fUpperPlanePositionY = 0.4f + (0.75f * (fPlaneX - 1.8f));
		}

		//Lower plane 
		fLowerPlanePositionY = -fUpperPlanePositionY;
	}

	//Paint
	if (bBharatAnimationComplete == TRUE)
	{
		for (i = 0; i < 6; i++)
		{
			if (fMiddlePlanePositionX >= fLetterCenterX[i])
			{
				bLetterPainted[i] = TRUE;
			}
		}
	}
}

void uninitialize(void)
{
	//code
	PlaySound(NULL, NULL, 0);

	//if exitting in full screen 1st restore and then proecced.
	if (bFullscreen == TRUE)
	{
		toggleFullscreen();
		bFullscreen = FALSE;
	}

	//1st check the current context and if it is then make it uncurrent
	if (wglGetCurrentContext() == ghrc)
	{
		wglMakeCurrent(NULL, NULL);
	}

	//now destroy the rendering context
	if (ghrc)
	{
		wglDeleteContext(ghrc);
		ghrc = NULL;
	}

	//destroy the device context
	if (ghdc)
	{
		ReleaseDC(ghwnd, ghdc);
		ghdc = NULL;
	}

	//Destroy Window
	if (ghwnd)
	{
		DestroyWindow(ghwnd);
		ghwnd = NULL;
	}

	//close log file
	if (gpFile)
	{
		fprintf(gpFile, "Program Terminated Succesfully!!!\n");
		fclose(gpFile);
		gpFile = NULL;
	}
}
