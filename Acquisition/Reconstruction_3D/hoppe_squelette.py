
import numpy as np
import mcubes
from scipy import spatial

p = np.loadtxt('armadillo_sub.xyz')

#compute the enclosing grid
min_p = np.min(p, axis=0)
max_p = np.max(p, axis=0)

X, Y, Z = np.mgrid[min_p[0]:max_p[0]:100j, min_p[1]:max_p[1]:100j, min_p[2]:max_p[2]:100j]
kdtree = spatial.KDTree(p[:, :3])

u = np.zeros_like(X)

for i in range(X.shape[0]):
    for j in range(X.shape[1]):
        for k in range(X.shape[2]):

            query = np.array([X[i,j,k], Y[i,j,k], Z[i,j,k]]) # point courant
            dist, idx = kdtree.query(query)                  # distance et indice du point le plus proche
            nearest_point = p[idx, :3]  # Le point le plus proche
            normal = p[idx, 3:]  # Normale associée à ce point
            signed_dist = np.dot(query - nearest_point, normal)

            u[i,j,k] = signed_dist

vertices, triangles = mcubes.marching_cubes(u,0)

mcubes.export_obj(vertices, triangles, 'result.obj')
