#include <iostream>
#include <thread>
#include <Windows.h>
#include <chrono>
#include <vector>

using namespace std;

wstring tetromino[7];
// playing field dimensions
int nFieldWidth = 15;
int nFieldHeight = 20;
unsigned char *pField = NULL;

int nScreenWidth = 80;
int nScreenHeight = 30;

// function to rotate the piece
int Rotate(int px, int py, int r)
{
    switch (r % 4)
    {
    case 0:
        return py * 4 + px;
    case 1:
        return 12 + py - (px * 4);
    case 2:
        return 15 - (py * 4) - px;
    case 3:
        return 3 - py + (px * 4);
    }
    return 0;
}

// For Collision detection
bool DoesPieceFit(int nTetromino, int nRotation, int nPosX, int nPosY)
{

    for (int px = 0; px < 4; px++)
        for (int py = 0; py < 4; py++)
        {
            // curr val of index of piece
            int pi = Rotate(px, py, nRotation);

            // curr val of index of field
            int fi = (nPosY + py) * nFieldWidth + (nPosX + px);

            if (nPosX + px >= 0 && nPosX + px < nFieldWidth)
            {
                if (nPosY + py >= 0 && nPosY + py < nFieldHeight)
                {
                    if (tetromino[nTetromino][pi] == L'X' && pField[fi] != 0)
                    {
                        return false; // fail on first hit
                    }
                }
            }
        }

    return true;
}

int main()
{
    // create assets
    tetromino[0].append(L"..X.");
    tetromino[0].append(L"..X.");
    tetromino[0].append(L"..X.");
    tetromino[0].append(L"..X.");

    tetromino[1].append(L"..X.");
    tetromino[1].append(L".XX.");
    tetromino[1].append(L".X..");
    tetromino[1].append(L"....");

    tetromino[2].append(L".X..");
    tetromino[2].append(L".XX.");
    tetromino[2].append(L"..X.");
    tetromino[2].append(L"....");

    tetromino[3].append(L"....");
    tetromino[3].append(L".XX.");
    tetromino[3].append(L".XX.");
    tetromino[3].append(L"....");

    tetromino[4].append(L"..X.");
    tetromino[4].append(L".XX.");
    tetromino[4].append(L"..X.");
    tetromino[4].append(L"....");

    tetromino[5].append(L"....");
    tetromino[5].append(L".XX.");
    tetromino[5].append(L"..X.");
    tetromino[5].append(L"..X.");

    tetromino[6].append(L"....");
    tetromino[6].append(L".XX.");
    tetromino[6].append(L".X..");
    tetromino[6].append(L".X..");

    pField = new unsigned char[nFieldWidth * nFieldHeight];
    for (int x = 0; x < nFieldWidth; x++)
    {
        for (int y = 0; y < nFieldHeight; y++)
        {
            pField[y * nFieldWidth + x] = (x == 0 || x == nFieldWidth - 1 || y == nFieldHeight - 1) ? 9 : 0; // set the playing field border to 9 else to 0
        }
    }

    // using the command line as a screen buffer which will hold the screen content
    wchar_t *screen = new wchar_t[nScreenHeight * nScreenWidth]; // allocate memory for the screen buffer
    for (int i = 0; i < nScreenWidth * nScreenHeight; i++)
        screen[i] = L' ';                                                                                              // initialize screen buffer, L' ' is a wide space character
    HANDLE hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL); /*Creates a new console screen buffer, separate from the default one.
                                                                                                                       GENERIC_READ | GENERIC_WRITE: Allows both reading from and writing to the buffer.
                                                                                                                       0: Default security attributes.
                                                                                                                       NULL: No security descriptor.
                                                                                                                       CONSOLE_TEXTMODE_BUFFER: Specifies that this is a text-mode screen buffer.
                                                                                                                       Returns a handle (hConsole) that you will use to manipulate this screen buffer.*/
    SetConsoleActiveScreenBuffer(hConsole);                                                                            // makes hConsole the active buffer
    DWORD dwBytesWritten = 0;

    // Set buffer size and window size
    SMALL_RECT rectWindow = {0, 0, static_cast<SHORT>(nScreenWidth - 1), static_cast<SHORT>(nScreenHeight - 1)};
    SetConsoleWindowInfo(hConsole, TRUE, &rectWindow);

    COORD coord = {static_cast<SHORT>(nScreenWidth), static_cast<SHORT>(nScreenHeight)};
    SetConsoleScreenBufferSize(hConsole, coord);

    // Game Loop
    bool bGameOver = false;

    int nCurrentPiece = 0;
    int nCurrentRotation = 0;
    int nCurrentX = nFieldWidth / 2;
    int nCurrentY = 0;

    bool bKey[4];
    bool bRotateHold = false;

    int nSpeed = 20;
    int nSpeedCounter = 0;
    bool bForceDown = false;
    int nPieceCount = 0; // To increase speed with progress
    int nScore = 0;      // Keep Track of player score

    vector<int> vLines;

    while (!bGameOver)
    {
        // GAME TIMING ================================== for speed consistency across systems
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        nSpeedCounter++;
        bForceDown = (nSpeedCounter == nSpeed);

        // INPUT  =============================================
        for (int k = 0; k < 4; k++)
        {
            bKey[k] = (0x8000 & GetAsyncKeyState((unsigned char)("\x27\x25\x28Z"[k]))) != 0; // checks if the right, left ,down arrow and the z key is pressed or not
        }

        // GAME LOGIC  =================================================
        if (bKey[1]) // left arrow
        {
            if (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX - 1, nCurrentY))
            {
                nCurrentX = nCurrentX - 1;
            }
        }

        if (bKey[0]) // right arrow
        {
            if (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX + 1, nCurrentY))
            {
                nCurrentX = nCurrentX + 1;
            }
        }

        if (bKey[2]) // down arrow
        {
            if (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY + 1))
            {
                nCurrentY = nCurrentY + 1;
            }
        }

        if (bKey[3]) // Z key
        {
            if (!bRotateHold && DoesPieceFit(nCurrentPiece, nCurrentRotation + 1, nCurrentX, nCurrentY))
            {
                nCurrentRotation += 1;
                bRotateHold = true;
            }
        }
        else
        {
            bRotateHold = false;
        }

        if (bForceDown)
        {
            if (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY + 1))
            {
                nCurrentY = nCurrentY + 1;
            }
            else
            {
                // lock current piece in the field
                for (int px = 0; px < 4; px++)
                    for (int py = 0; py < 4; py++)
                        if (tetromino[nCurrentPiece][Rotate(px, py, nCurrentRotation)] == L'X')
                            pField[(nCurrentY + py) * nFieldWidth + (nCurrentX + px)] = nCurrentPiece + 1;

                // to increase speed
                nPieceCount++;
                if (nPieceCount % 10 == 0)
                    if (nSpeed >= 10)
                        nSpeed--;

                // Check for full horizontal lines

                for (int py = 0; py < 4; py++)
                {
                    if (nCurrentY + py < nFieldHeight - 1)
                    {
                        bool bline = true;
                        for (int px = 1; px < nFieldWidth - 1; px++)
                        {
                            bline &= (pField[(nCurrentY + py) * nFieldWidth + px]) != 0;
                        }

                        if (bline)
                        {
                            // Remove line, set to =
                            for (int px = 1; px < nFieldWidth - 1; px++)
                            {
                                pField[(nCurrentY + py) * nFieldWidth + px] = 8;
                            }

                            vLines.push_back(nCurrentY + py);
                        }
                    }
                }

                // Scoring
                nScore += 25;
                if (!vLines.empty())
                    nScore += (1 << vLines.size()) * 100; // 25 score for every piece,
                                                          // if lines formed ->
                                                          // 100 if 1 line and exponentially increases with every additional lines

                // Choose next piece
                nCurrentX = nFieldWidth / 2;
                nCurrentY = 0;
                nCurrentRotation = 0;
                nCurrentPiece = rand() % 7;

                // if piece does not fit
                bGameOver = !DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY);
            }
            nSpeedCounter = 0;
        }

        // RENDER OUTPUT  ================================================

        // Draw Field
        for (int x = 0; x < nFieldWidth; x++)
            for (int y = 0; y < nFieldHeight; y++)
                screen[(y + 2) * nScreenWidth + (x + 2)] = L" ABCDEFG=#"[pField[y * nFieldWidth + x]];

        // Draw Current Piece
        for (int px = 0; px < 4; px++)
            for (int py = 0; py < 4; py++)
                if (tetromino[nCurrentPiece][Rotate(px, py, nCurrentRotation)] == L'X')
                    screen[(nCurrentY + py + 2) * nScreenWidth + (nCurrentX + px + 2)] = nCurrentPiece + 65;

        // Draw Score
        swprintf_s(&screen[2 * nScreenWidth + nFieldWidth + 6], 16, L"SCORE: %8d", nScore);

        if (!vLines.empty())
        {

            // Display Frame (cheekily to draw lines), Like a little animation
            WriteConsoleOutputCharacterW(hConsole, screen, nScreenWidth * nScreenHeight, {0, 0}, &dwBytesWritten);
            std::this_thread::sleep_for(std::chrono::milliseconds(400));

            for (auto &v : vLines)
            {
                for (int px = 1; px < nFieldWidth - 1; px++)
                {
                    for (int py = v; py > 0; py--)
                    {
                        pField[py * nFieldWidth + px] = pField[(py - 1) * nFieldWidth + px];
                    }
                    pField[px] = 0;
                }
            }
            vLines.clear();
        }

        // Display the frame
        WriteConsoleOutputCharacterW(hConsole, screen, nScreenWidth * nScreenHeight, {0, 0}, &dwBytesWritten);
    }

    // On GameOver
    CloseHandle(hConsole);
    cout << "Game Over!! Score: " << nScore << endl;
    system("pause");

    return 0;
}
