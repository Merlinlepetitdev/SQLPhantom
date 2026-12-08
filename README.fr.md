# SQLPhantom

> Projet expérimental de recherche en cybersécurité offensive, développé en C pour étudier les communications réseau et les mécanismes de sécurité dans des environnements contrôlés.

## Présentation

SQLPhantom est un prototype personnel développé en C sous Windows.

Son objectif est d'explorer plusieurs notions liées à la cybersécurité offensive et aux communications réseau, notamment :

- Les communications TCP entre plusieurs programmes.
- La création et la gestion de sockets avec Winsock.
- L'étude des vulnérabilités liées aux injections SQL.
- L'analyse des mécanismes de filtrage réseau.
- La gestion des connexions et des erreurs réseau.
- L'architecture client/serveur et les systèmes de relais.

## Architecture

Le projet repose sur plusieurs composants :

- **Client** : composant chargé des communications réseau.
- **Serveur / Relais** : composant chargé de recevoir et de transmettre les données.
- **Communication TCP** : couche de transport entre les différents composants.

L'architecture est expérimentale et susceptible d'évoluer.

## Technologies

| Technologie | Utilisation |
|---|---|
| C | Langage principal |
| Winsock2 | Communications réseau |
| TCP | Transport des données |
| SQLite | Expérimentation SQL |
| Windows API | Interactions avec Windows |
| Git | Gestion du code source |

## État du projet

**Statut : expérimental — en développement.**

SQLPhantom est un laboratoire personnel de recherche et d'apprentissage.

Le prototype n'est ni stable, ni audité, ni destiné à une utilisation en production.

Certaines fonctionnalités sensibles ne sont pas incluses dans la version publique.

## Utilisation responsable

SQLPhantom est destiné à la recherche, à l'apprentissage et aux tests de sécurité dans des environnements isolés ou explicitement autorisés.

Toute expérimentation doit respecter les lois applicables et les autorisations du propriétaire des systèmes concernés.

## Contributions

Les contributions sont les bienvenues :

- Rapports de bugs.
- Revues de code.
- Suggestions d'architecture.
- Améliorations de la documentation.

Consultez `CONTRIBUTING.md` avant toute contribution.

## Sécurité

Pour signaler une vulnérabilité dans le projet, consultez `SECURITY.md`.

Ne publiez jamais de secrets, de mots de passe, de clés privées ou de données personnelles dans les issues.

## Licence

Consultez le fichier `LICENSE` pour connaître les conditions de réutilisation et de distribution du projet.

## Dépendances

- Compilateur C (MSVC)
- SQLite 3
- Windows SDK
- Winsock2 (bibliothèque réseau de Windows)

### SQLite

SQLPhantom utilise SQLite 3 pour la gestion de sa base de données.

SQLite est placé dans le domaine public (*Public Domain*).

Site officiel : https://sqlite.org/
Informations sur les droits d'auteur : https://sqlite.org/copyright.html