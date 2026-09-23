import pygame
def window_size():
    window_width =1000
    window_height =600
    return window_width, window_height
def menu_bg():
    menu =pygame.image.load('G:\植物大战僵尸+音效(1)\植物大战僵尸全套素材包\全套素材\菜单(menu).png')
    menu =pygame.transform.scale(menu,window_size())
    return menu
def play_game_bg():
    game_by =pygame.image.load('G:\植物大战僵尸+音效(1)\植物大战僵尸全套素材包\全套素材\背景1(background1).jpg')
    return game_bg

if __name__ == '__main__':
    window_size()
    menu_bg()
    play_game_bg()
