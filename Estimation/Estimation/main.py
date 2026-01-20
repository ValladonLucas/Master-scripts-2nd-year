import numpy as np
import matplotlib.pyplot as plt

def metropolis_hastings_uniform(T, a, b, sigma_q):
    # Initialisation de la chaîne
    x = np.zeros(T)
    x[0] = np.random.rand()  # premier échantillon aléatoire entre 0 et 1

    # Fonction de densité de probabilité cible : loi uniforme sur [-0.1, 0.9]
    def target_density(x):
        if -0.1 <= x <= 0.9:
            return 1 / (0.9 - (-0.1))
        else:
            return 0

    # Boucle de Metropolis-Hastings
    accept_count = 0
    for t in range(1, T):
        # Génération du candidat suivant
        x_cand = x[t-1] + sigma_q * np.random.randn()
        
        # Calcul de l'acceptation
        alpha = min(1, target_density(x_cand) / target_density(x[t-1]))
        u = np.random.rand()

        # Acceptation ou rejet
        if u < alpha:
            x[t] = x_cand
            accept_count += 1
        else:
            x[t] = x[t-1]

    # Calcul du taux d'acceptation
    acceptance_rate = accept_count / T
    print(f"Taux d'acceptation : {acceptance_rate * 100:.2f}%")

    return x

# Paramètres
T = 10000  # Taille de l'échantillon
a = -0.1  # Paramètre a de la loi uniforme
b = 0.9  # Paramètre b de la loi uniforme
sigma_q = 0.5  # Saut de la marche aléatoire

# Générer la série avec Metropolis-Hastings
x_samples = metropolis_hastings_uniform(T, a, b, sigma_q)

plt.plot(x_samples)
plt.show()

# Estimation de la densité empirique via un histogramme
plt.hist(x_samples, bins=50, density=True, alpha=0.7, label='Empirique')

# Superposer la loi uniforme théorique
x = np.linspace(-0.1, 0.9, 1000)
plt.plot(x, np.ones_like(x) / (b - a), 'r', label='Théorique')
plt.title('Comparaison entre densité empirique et théorique')
plt.legend()
plt.show()

# Fonction d'auto-corrélation normalisée
def autocorr(x, lag):
    return np.corrcoef(np.array([x[:-lag], x[lag:]]))[0, 1]

lags = np.arange(1, 100)
autocorrs = [autocorr(x_samples, lag) for lag in lags]

plt.plot(lags, autocorrs)
plt.title('Fonction d\'auto-corrélation')
plt.xlabel('Déplacement (lag)')
plt.ylabel('Auto-corrélation')
plt.show()
