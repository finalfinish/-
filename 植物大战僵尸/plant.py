import pygame
def plant_wdss():
    wdss =pygame.image.load('G:\植物大战僵尸+音效(1)\植物大战僵尸全套素材包\全套素材\框架_0(frame_0)(4).png')
    wdss =pygame.transform.scale(wdss,(80,80))
    return wdss
if __name__ == '__main__':
    plant_wdss()