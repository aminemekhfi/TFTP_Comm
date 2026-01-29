# SAE – Protocole de communication Client / Serveur (TFTP)

## 📌 Présentation

Ce projet a été réalisé dans le cadre de la SAE « Protocole de communication serveur et clients ».
Il consiste à implémenter en langage C un client et un serveur TFTP simplifié, basés sur le protocole UDP.

Le protocole implémenté s’inspire du TFTP (RFC 1350) et permet :
- le téléchargement de fichiers (RRQ)
- l’envoi de fichiers (WRQ)
- la gestion des erreurs
- la détection des pertes de paquets
- une interopérabilité avec un client TFTP standard

---

## 📁 Organisation du projet

v3/
├── bin/                # exécutables
│   ├── tftp_client
│   └── tftp_server
├── client/
│   ├── include/
│   └── src/
│       └── main.c
├── server/
│   ├── include/
│   └── src/
│       ├── main.c
│       └── tftp_server.c
├── commun/
│   ├── include/
│   └── src/
│       └── net_utils.c
├── server_files/       # fichiers stockés côté serveur
├── obj/                # fichiers objets
├── Makefile
└── README.md

---

## ⚙️ Compilation

Depuis la racine du projet :

make

Les exécutables sont générés dans le dossier bin/.

---

## ▶️ Exécution

### 🖥️ Lancer le serveur

cd bin
./tftp_server

Le serveur écoute en UDP sur le port 12345.

---

### 💻 Lancer le client

./tftp_client <ip_serveur> <nom_fichier>

Logique du client :
- si le fichier existe localement → WRQ (upload)
- sinon → RRQ (download)

Exemples :
./tftp_client 127.0.0.1 gros.txt
./tftp_client 127.0.0.1 upload.txt

---

## 🔄 Fonctionnement du protocole

### 📥 RRQ (Read Request)

Client → RRQ  
Serveur → DATA(1)  
Client → ACK(1)  
…  
Serveur → DATA(n < 512)  
Client → ACK(n)

### 📤 WRQ (Write Request)

Client → WRQ  
Serveur → ACK(0)  
Client → DATA(1)  
Serveur → ACK(1)  
…  
Client → DATA(n < 512)  
Serveur → ACK(n)

Les données sont envoyées par blocs de 512 octets maximum.

---

## ⏱️ Gestion des timeouts et retransmissions

- Les échanges utilisent des timeouts basés sur select()
- En cas d’absence d’ACK lors d’un upload (WRQ) :
  - le client retransmet automatiquement le dernier paquet DATA
  - nombre maximal de tentatives : 3
- En cas d’échec, le transfert est interrompu proprement

---

## ❌ Gestion des erreurs

### Côté serveur
Des paquets ERROR (opcode 5) sont envoyés dans les cas suivants :
- fichier inexistant (RRQ)
- fichier déjà existant (WRQ)
- erreur d’accès ou d’écriture

### Côté client
- les erreurs sont affichées
- les fichiers partiellement transférés sont supprimés
- les ressources sont libérées proprement

---

## 🔌 Interopérabilité

Le serveur a été testé avec le client standard tftp-hpa sous Linux :

tftp 127.0.0.1 12345  
tftp> get gros.txt  
tftp> put test_std.txt  

Les opérations RRQ, WRQ et ERROR ont été validées avec succès.

---

## ⚠️ Limitations connues

- Serveur mono-client (pas de gestion simultanée)
- Port utilisé : 12345 (et non 69) pour éviter les privilèges root
- Gestion complète des TID non implémentée
- Retransmissions principalement côté client (upload)

Ces choix sont volontaires et adaptés au cadre de la SAE.

---

## ✅ Conclusion

Ce projet met en œuvre un protocole client/serveur fonctionnel et robuste basé sur UDP.
Il respecte les principes fondamentaux du TFTP, gère les erreurs, les timeouts et démontre une interopérabilité avec des outils standards.

---

## 👤 Auteurs

Projet réalisé dans le cadre de la SAE Réseaux. 
- MOUATAMID Zakaria
- Ahmed Amine MEKHFI
