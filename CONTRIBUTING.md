# Guide de Contribution - LCNL

Merci de votre intérêt pour contribuer à LCNL ! Ce document explique comment participer au projet.

## 🤝 Comment contribuer

### Rapporter des bugs

1. Vérifiez que le bug n'a pas déjà été rapporté dans les issues
2. Créez une nouvelle issue avec le label "bug"
3. Incluez :
   - Description détaillée du problème
   - Étapes pour reproduire
   - Comportement attendu vs comportement observé
   - Version de Linux et environnement de bureau
   - Logs pertinents

### Proposer des améliorations

1. Créez une issue avec le label "enhancement"
2. Décrivez clairement l'amélioration proposée
3. Expliquez pourquoi cette amélioration serait utile
4. Si possible, proposez une implémentation

### Ajouter des applications

Pour ajouter des applications éducatives à la liste par défaut :

1. Modifiez `data/applications.json`
2. Ajoutez l'application dans la catégorie appropriée
3. Suivez le format existant :
```json
{
  "name": "Nom de l'application",
  "exec": "commande-executable",
  "description": "Description courte et claire"
}
```
4. Testez que l'application se lance correctement
5. Soumettez une pull request

### Contribuer au code

#### Prérequis

- Connaissance de C++ (C++17)
- Familiarité avec GTK+ 3
- Git

#### Processus

1. **Fork** le projet
2. **Clone** votre fork
   ```bash
   git clone https://github.com/votre-username/LCNL.git
   cd LCNL
   ```

3. **Créez une branche** pour votre fonctionnalité
   ```bash
   git checkout -b feature/ma-nouvelle-fonctionnalite
   ```

4. **Développez** votre fonctionnalité
   - Suivez le style de code existant
   - Commentez le code complexe
   - Testez vos modifications

5. **Committez** vos changements
   ```bash
   git add .
   git commit -m "Description claire des changements"
   ```

6. **Poussez** vers votre fork
   ```bash
   git push origin feature/ma-nouvelle-fonctionnalite
   ```

7. **Créez une Pull Request** sur GitHub

## 📝 Standards de code

### Style C++

- Indentation : 4 espaces
- Accolades : style K&R
- Nommage :
  - Classes : `PascalCase`
  - Fonctions/méthodes : `snake_case`
  - Variables : `snake_case`
  - Constantes : `UPPER_SNAKE_CASE`

Exemple :
```cpp
class MonApplication {
private:
    int ma_variable;
    const int MA_CONSTANTE = 42;
    
public:
    void ma_fonction() {
        if (condition) {
            // code
        }
    }
};
```

### Commentaires

- Utilisez des commentaires pour expliquer le "pourquoi", pas le "quoi"
- Documentez les fonctions publiques
- Utilisez des commentaires en français (projet francophone)

### Commits

Format des messages de commit :
```
Type: Description courte (max 50 caractères)

Description détaillée si nécessaire (max 72 caractères par ligne)

- Point 1
- Point 2
```

Types de commits :
- `Feature:` Nouvelle fonctionnalité
- `Fix:` Correction de bug
- `Docs:` Documentation
- `Style:` Formatage, pas de changement de code
- `Refactor:` Refactorisation
- `Test:` Ajout de tests
- `Chore:` Maintenance

## 🧪 Tests

Avant de soumettre une PR :

1. **Compilez** sans erreurs ni warnings
   ```bash
   make clean
   make
   ```

2. **Testez** l'application
   ```bash
   ./lcnl
   ```

3. **Vérifiez** que :
   - Toutes les catégories s'affichent correctement
   - La recherche fonctionne
   - Les applications se lancent (celles installées)
   - Aucun crash ou comportement étrange

## 📋 Checklist PR

Avant de soumettre votre Pull Request, vérifiez :

- [ ] Le code compile sans erreurs
- [ ] Le code suit les standards du projet
- [ ] Les commentaires sont à jour
- [ ] Les modifications ont été testées
- [ ] Le README est mis à jour si nécessaire
- [ ] Les nouveaux fichiers sont ajoutés au .gitignore si nécessaire
- [ ] La description de la PR est claire et détaillée

## 🎯 Priorités actuelles

Domaines où nous avons particulièrement besoin d'aide :

1. **Tests** : Créer une suite de tests
2. **Traductions** : Support multi-langue
3. **Thèmes** : Support des thèmes sombre/clair
4. **Documentation** : Améliorer la documentation utilisateur
5. **Performances** : Optimisation du chargement
6. **Accessibilité** : Améliorer l'accessibilité

## 💡 Idées de contributions

### Faciles
- Ajouter des applications à la liste
- Corriger des fautes de frappe
- Améliorer la documentation
- Ajouter des icônes manquantes

### Moyennes
- Implémenter la fonction de recherche
- Ajouter un système de favoris
- Créer des thèmes personnalisés
- Améliorer l'interface utilisateur

### Difficiles
- Implémenter un système de plugins
- Créer un mode kiosque
- Ajouter des statistiques d'utilisation
- Intégration avec les gestionnaires de paquets

## 🔐 Sécurité

Si vous découvrez une vulnérabilité de sécurité :

1. **NE PAS** créer une issue publique
2. Contactez les mainteneurs en privé
3. Décrivez la vulnérabilité en détail
4. Attendez la correction avant de divulguer

## 📜 Licence

En contribuant à LCNL, vous acceptez que vos contributions soient sous licence GPL-3.0.

## ❓ Questions

Des questions sur la contribution ?

- Ouvrez une issue avec le label "question"
- Contactez les mainteneurs
- Consultez la documentation existante

## 🙏 Remerciements

Merci à tous les contributeurs qui aident à améliorer LCNL !

---

**Ensemble, rendons l'éducation numérique sur Linux encore meilleure !** 🚀
