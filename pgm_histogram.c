import cv2 as cv
import numpy as np
import matplotlib.pyplot as plt
import os

def grayHistogram():
    root= os.getcwd()
    imgPath= os.path.join(root,'demoImages\\cutepic1.jpg')
    img=cv.imread(imgPath,cv.IMREAD_GRAYSCALE)

plt.figure()
plt.imshow(img,cmap='gray')

if __name__ == "__main__":
    
grayHistogram()