#include <string>
#include <iostream>
#include <SDL2/SDL.h>
#include <utility>
#pragma once
class PSDL_WINDOW
{
private:
    SDL_Window *windowHandle;
    std::string title;
    int xPosition;
    int yPostion;
    int width;
    int hight;
    bool shouldBeShown;
    SDL_Renderer *renderer;

public:
    PSDL_WINDOW(std::string title, int xPostion, int yPostion, int width, int hight, bool shouldBeShown)
    {
        if (shouldBeShown)
        {
            this->windowHandle = SDL_CreateWindow(title.c_str(), xPosition, yPostion, width, hight, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
        }
        else
        {
            this->windowHandle = SDL_CreateWindow(title.c_str(), xPosition, yPostion, width, hight, SDL_WINDOW_HIDDEN);
        }

        if (!this->windowHandle)
        {
            std::cout << "Could not create window. Name: " << title << std::endl;
        }

        this->title = title;
        this->xPosition = xPosition;
        this->yPostion = yPostion;
        this->width = width;
        this->hight = hight;
        this->shouldBeShown = shouldBeShown;
        this->renderer = SDL_CreateRenderer(this->windowHandle, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    }

    ~PSDL_WINDOW()
    {
        SDL_DestroyRenderer(this->renderer);
        SDL_DestroyWindow(this->windowHandle);
    }

    SDL_Window *getWindowHandle()
    {
        return this->windowHandle;
    }
    // No setter beacuse it would be stupid

    int getXPostion()
    {
        return this->xPosition;
    }
    void setXPosition(int xPosition)
    {
        SDL_SetWindowPosition(this->windowHandle, xPosition, this->yPostion);
    }

    int getYPosition()
    {
        return this->yPostion;
    }
    void setYPosition(int yPosition)
    {
        SDL_SetWindowPosition(this->windowHandle, this->xPosition, yPosition);
    }

    // Returns both the x and y coords using a pair
    std::pair<int, int> getPostion()
    {
        return {this->xPosition, this->yPostion};
    }
    void setCoordinates(int xPosition, int yPosition)
    {
        SDL_SetWindowPosition(this->windowHandle, xPosition, yPosition);
    }

    // My idea is that I have a renderer for every window, since I will be drawing something inside the window and need a render for that.
    // I know that when I create a window I can draw inside it right away.
    SDL_Renderer *getRenderer()
    {
        return this->renderer;
    }
    void setRenderer(SDL_Renderer *renderer)
    {
        this->renderer = renderer;
    }
};