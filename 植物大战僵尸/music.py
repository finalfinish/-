import pygame
def menu_music():
    pygame.mixer.music.load('G:\植物大战僵尸+音效(1)\music\menu.mp3')
    pygame.mixer.music.play(loops=-1)

def play_game_music():
    pygame.mixer.music.load('G:\植物大战僵尸+音效(1)\music\pvz.mp3')
    pygame.mixer.music.play(loops=-1)

def planting_music():
    planting=pygame.mixer.Sound('G:\植物大战僵尸+音效(1)\music\种植音效.mp3')
    planting.play()

if __name__ == '__main__':
    menu_music()
    play_game_music()
    planting_music()