import numpy as np
import cv2
from matplotlib import pyplot as plt

cap = cv2.VideoCapture(0)

contours = False
apply_transform = False
interet = False
i = 0
lines_persistantes = []  # Liste pour stocker les lignes de Hough détectées

# points d'intérêts
orb = cv2.ORB_create()

while(True):
    ret, frame = cap.read()  # Capture une frame de la vidéo
    frame_copy = frame.copy()  # Faire une copie de la frame pour superposer les lignes persistantes
    key = cv2.waitKey(1)  # On évalue la touche pressée

    # Basculer la détection des contours avec 'c'
    if key & 0xFF == ord('c'):
        contours = not contours

    # Si la détection de contours est activée
    if contours:
        # Appliquer Canny pour détecter les contours
        edges = cv2.Canny(frame, 100, 200)

        # Si 'h' est pressé, on détecte les lignes de Hough
        if key & 0xFF == ord('h'):
            # Détection des lignes de Hough sur l'image des contours
            lines = cv2.HoughLinesP(edges, 1, np.pi / 180, 150, minLineLength=50, maxLineGap=10)

            if lines is not None:
                # Ajouter les lignes détectées à la liste des lignes persistantes
                for line in lines:
                    lines_persistantes.append(line)

    # Tracer toutes les lignes persistantes sur la frame originale
    for line in lines_persistantes:
        x1, y1, x2, y2 = line[0]
        cv2.line(frame_copy, (x1, y1), (x2, y2), (0, 255, 0), 2)  # Tracer les lignes sur la copie de l'image

    # Si la touche 'r' est pressée, on réinitialise les lignes persistantes
    if key & 0xFF == ord('r'):
        lines_persistantes.clear()  # Effacer toutes les lignes
        print('Lignes réinitialisées')

    # Si 'q' est pressé, quitter la boucle
    if key & 0xFF == ord('q'):
        break

    # Si 's' est pressé, sauvegarder une capture d'écran
    if key & 0xFF == ord('s'):
        # Conversion de BGR (OpenCV) à RGB (Matplotlib)
        frame_rgb = cv2.cvtColor(frame_copy, cv2.COLOR_BGR2RGB)
        plt.imsave(fname=f'./screenshot{i}.png', arr=frame_rgb)
        i += 1
        print('Image sauvegardée')

    # Si 't' est pressé, appliquer ou arrêter la transformation
    if key & 0xFF == ord('t'):
        apply_transform = not apply_transform

    if apply_transform:
        # Transformation affine
        s = 1  # Échelle (pas de mise à l'échelle ici)
        theta = np.radians(180)  # Conversion de l'angle en radians
        alpha = s * np.cos(theta)
        beta = s * np.sin(theta)
        tx, ty = 0, 0  # Pas de translation
        cx, cy = frame.shape[1] // 2, frame.shape[0] // 2  # Centre de l'image

        # Matrice de transformation affine
        M = np.array([[alpha, beta, (1 - alpha) * cx - beta * cy + tx], 
                      [-beta, alpha, beta * cx + (1 - alpha) * cy + ty]])

        # Appliquer la transformation
        frame_copy = cv2.warpAffine(frame_copy, M, (frame_copy.shape[1], frame_copy.shape[0]), flags=cv2.INTER_LINEAR, borderMode=cv2.BORDER_CONSTANT)


    if key & 0xFF == ord('i'):
        interet = not interet
    if interet:
        kp = orb.detect(frame_copy, None) # Détection des "keypoints" sur la frame courante
        frame_copy = cv2.drawKeypoints(frame_copy, kp, None, color=(0,255,0), flags=0) # L'image res contient les "keypoints" affichés sur la frame courante


    aruco_dict = cv2.aruco.getPredefinedDictionary(cv2.aruco.DICT_4X4_50)
    aruco_parameters = cv2.aruco.DetectorParameters()
    aruco_detector = cv2.aruco.ArucoDetector(dictionary=aruco_dict, detectorParams=aruco_parameters)
    corners, ids, rejectedPoints = aruco_detector.detectMarkers(frame_copy)
    I_aruco = cv2.aruco.drawDetectedMarkers(frame_copy, corners, ids)

    # Application d'une transformation non linéaire
    row, cols, _ = frame_copy.shape
    cx, cy = cols // 2, row // 2

    delta = 50
    sigmax = 50
    sigmay = 50
    A = 50
    x, y = np.meshgrid(np.arange(cols), np.arange(row))
    xt = x - cx
    yt = y - cy
    alpha = np.angle(xt + 1j * yt)

    # Passe bande
    deltax = A*np.cos(alpha) * np.exp(-((yt**2+xt**2-delta**2)/(sigmax*np.sqrt(xt**2+yt**2)))**2)
    deltay = A*np.sin(alpha) * np.exp(-((yt**2+xt**2-delta**2)/(sigmay*np.sqrt(xt**2+yt**2)))**2)

    # Gaussienne 2D
    # deltax = A*np.cos(alpha) * np.exp(-(xt**2/sigmax+yt**2/sigmay))
    # deltay = A*np.sin(alpha) * np.exp(-(xt**2/sigmax+yt**2/sigmay))


    Dx = x + deltax
    Dy = y + deltay
    Dx = np.clip(Dx, 0, cols).astype(np.float32)
    Dy = np.clip(Dy, 0, row).astype(np.float32)
    frame_copy = cv2.remap(frame_copy, Dx, Dy, cv2.INTER_LINEAR)


    # Affichage de la vidéo avec les lignes persistantes et la transformation (si activée)
    cv2.imshow('Capture_Video', frame_copy)

cap.release()
cv2.destroyAllWindows()
