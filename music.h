#include <ncurses.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>

void play_music(const char *filename) {
    // Initialize SDL2 and SDL2_mixer
    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("SDL_mixer could not initialize! SDL_mixer Error: %s\n", Mix_GetError());
        SDL_Quit();
        return;
    }

    // Load the music file
    Mix_Music *music = Mix_LoadMUS(filename);
    if (!music) {
        printf("Failed to load music! SDL_mixer Error: %s\n", Mix_GetError());
        Mix_CloseAudio();
        SDL_Quit();
        return;
    }

    // Play the music
    Mix_PlayMusic(music, -1);  // -1 for infinite loop

    // Wait for user to press Enter to stop
    // printw("Press Enter to stop music...\n");
    refresh();
    // getchar();

    // Clean up
    // Mix_FreeMusic(music);
    // Mix_CloseAudio();
    // SDL_Quit();
}

int music() {
    // Initialize ncurses
    initscr();
    noecho();
    cbreak();

    // Print some text
    // printw("Welcome to the game with music!\n");
    // printw("Press any key to start playing music...\n");
    refresh();

  

    
    play_music("music.mp3");

    endwin();

    return 0;
}
