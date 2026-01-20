import numpy as np
import torch
import mcubes
from torch import nn
from scipy import spatial
from matplotlib import pyplot as plt
import torch.nn.functional as F

class GeomNet(nn.Module):
    def __init__(self, nlayers, nneurons):
        super(GeomNet, self).__init__()
        self.nlayers = nlayers
        self.nneurons = nneurons
        self.layers = nn.ModuleList([])
        for i in range(nlayers):
            if i == 0:
                self.layers.append(nn.Linear(3, nneurons))
            elif i == nlayers-1:
                self.layers.append(nn.Linear(nneurons, 1))
            else:
                self.layers.append(nn.Linear(nneurons, nneurons))

    def forward(self,x):
        for i in range(self.nlayers-1):
            x = F.relu(self.layers[i](x))
        x = self.layers[-1](x)
        return x

#Cette fonction calcule le gradient de la sortie par rapport à l 'entrée (utile pour la contrainte eikonale)    
def gradient(y, x, grad_outputs=None):
    if grad_outputs is None:
        grad_outputs = torch.ones_like(y)
    grad = torch.autograd.grad(y, [x], grad_outputs=grad_outputs, create_graph=True)[0]
    return grad


#fonction qui calcule la loss d'alignement des normales
def sdf_loss_align(grad, normals):
    return (1-nn.functional.cosine_similarity(grad, normals, dim = 1)).mean()


def evaluate_loss(geomnet, p, device, lpc, leik, lambda_pc, lambda_eik, batch_size=2000, pc_batch_size=2000):
    pts_random = torch.rand((batch_size, 3), device = device)
    pts_random.requires_grad = True
  
    sample = torch.randint(p.shape[0], (pc_batch_size,))

    sample_pc = p[sample,0:3]
    sample_nc = p[sample,3:]

    #TODO: get the sdf
    sdf_pc = geomnet(sample_pc)
    sdf_random = geomnet(pts_random)

    #TODO: get the gradient
    grad_pc = gradient(sdf_pc, sample_pc)
    grad_random = gradient(sdf_random, pts_random)
  
    # TODO compute and store the losses
    loss_pc = sdf_loss_align(grad_pc, sample_nc) + torch.mean(abs(sdf_pc))
    loss_eik = torch.mean((torch.norm(grad_random, p=2, dim=1) - 1) ** 2)
    
    # append all the losses
    lpc.append(float(loss_pc))
    leik.append(float(loss_eik))
  
    # sum the losses
    loss = lambda_pc*loss_pc + lambda_eik*loss_eik

    return loss



def main() :
    p = np.loadtxt('armadillo_sub.xyz')
    
    #TODO calcul de la boite englobante
    min_p = np.min(p, axis=0)
    max_p = np.max(p, axis=0)
    
    #TODO normaliser la forme
    p[:,0:3] = (p[:,0:3] - min_p[:3])/(max_p[:3] - min_p[:3])

    min_p = np.min(p, axis=0)
    max_p = np.max(p, axis=0)

    nl = 6
    nn = 128
    geomnet = GeomNet(nl, nn)
    device = torch.device('cuda' if torch.cuda.is_available() else 'cpu')

    geomnet.to(device)
    points = torch.from_numpy(p).float().to(device)
    points.requires_grad = True

    lpc, leik = [], []
    lambda_pc = 0.9
    lambda_eik = 1

    optim = torch.optim.Adam(params = geomnet.parameters(), lr=1e-3)

    nepochs=5000
    
    for epoch in range(nepochs):
        # Remettre à zero le gradient
        optim.zero_grad()
        
        # Calculer la loss
        loss = evaluate_loss(geomnet, points, device, lpc, leik, lambda_pc, lambda_eik)

        # Calculer les gradients
        loss.backward()

        # Faire un pas d'optimisation
        optim.step()
    print("Training done")

    #TODO creer une grille, et s'en servir pour le marching cubes (similaire à la méthode "classique")

    X, Y, Z = np.mgrid[min_p[0]:max_p[0]:100j, min_p[1]:max_p[1]:100j, min_p[2]:max_p[2]:100j]

    u = np.zeros_like(X)

    for i in range(X.shape[0]):
        for j in range(X.shape[1]):
            for k in range(X.shape[2]):
                query = np.array([X[i,j,k], Y[i,j,k], Z[i,j,k]]) # point courant
                signed_dist = geomnet(torch.from_numpy(query).float().to(device)).item()
                u[i,j,k] = signed_dist

    vertices, triangles = mcubes.marching_cubes(u,0)
    mcubes.export_obj(vertices, triangles, 'result2.obj')
        

    # display the loss
    plt.figure(figsize=(6,4))
    plt.yscale('log')
    plt.plot(lpc, label = 'Point cloud loss ({:.2f})'.format(lpc[-1]))
    plt.plot(leik, label = 'Eikonal loss ({:.2f})'.format(leik[-1]))
    plt.xlabel("Epochs")
    plt.legend()
    plt.savefig("loss.pdf")
    plt.close()

main()
        
