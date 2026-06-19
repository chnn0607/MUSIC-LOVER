#!/usr/bin/env python3
"""
MyMusicDNA - Script d'Installation
Facilite l'installation et la configuration du projet
"""

import os
import sys
import platform
import subprocess

def print_banner():
    print("""
    🎵 ═══════════════════════════════════════════════════════ 🎵
    🎵     MyMusicDNA - AI Music Explorer                     🎵
    🎵     Installation & Configuration Setup                 🎵
    🎵 ═══════════════════════════════════════════════════════ 🎵
    """)

def check_system():
    system = platform.system()
    print(f"🖥️  Système: {system}")
    return system

def check_dependencies():
    deps = {
        'gcc': 'GCC (compilateur C)',
        'make': 'Make (build system)',
        'sqlite3': 'SQLite3',
    }
    
    print("\n🔍 Vérification des dépendances...")
    missing = []
    
    for cmd, name in deps.items():
        try:
            subprocess.run(['which' if platform.system() != 'Windows' else 'where', cmd],
                         capture_output=True, check=True)
            print(f"✅ {name}")
        except:
            print(f"❌ {name} (manquant)")
            missing.append(cmd)
    
    return len(missing) == 0

def install_dependencies():
    system = platform.system()
    
    print("\n📦 Installation des dépendances...")
    
    if system == 'Linux':
        if os.path.exists('/etc/debian_version'):
            cmd = 'sudo apt-get install -y build-essential gcc sqlite3 libsqlite3-dev libcurl4-openssl-dev'
            os.system(cmd)
        elif os.path.exists('/etc/redhat-release'):
            cmd = 'sudo yum install -y gcc sqlite-devel libcurl-devel'
            os.system(cmd)
    
    elif system == 'Darwin':  # macOS
        os.system('brew install sqlite curl')
    
    elif system == 'Windows':
        print("⚠️  Sur Windows, installer manuellement:")
        print("   1. MinGW: https://www.mingw-w64.org/")
        print("   2. SQLite3: https://www.sqlite.org/download.html")
        print("   3. libcurl: https://curl.se/download.html")

def compile_backend():
    print("\n🔨 Compilation du backend...")
    os.chdir('backend')
    
    if os.system('make clean') == 0 and os.system('make') == 0:
        print("✅ Compilation réussie")
        os.chdir('..')
        return True
    else:
        print("❌ Erreur de compilation")
        os.chdir('..')
        return False

def create_database():
    print("\n💾 Création de la base de données...")
    # La BD est créée automatiquement par le serveur
    print("✅ Prête à être créée au premier lancement")

def config_environment():
    print("\n⚙️  Configuration de l'environnement...")
    
    # Vérifier/créer le fichier de configuration
    if not os.path.exists('backend/config.h'):
        print("❌ config.h manquant")
        return False
    
    print("✅ Configuration OK")
    return True

def launch_server():
    print("\n🚀 Lancement du serveur...")
    print("📍 Accédez à http://localhost:8080")
    print("\nAppuyez sur Ctrl+C pour arrêter le serveur\n")
    
    os.system('cd backend && ./server' if platform.system() != 'Windows' else 'cd backend && server.exe')

def main():
    print_banner()
    
    # 1. Vérifier le système
    system = check_system()
    
    # 2. Vérifier les dépendances
    if not check_dependencies():
        print("\n⚠️  Certaines dépendances manquent")
        response = input("Voulez-vous les installer? (y/n): ")
        if response.lower() == 'y':
            install_dependencies()
        else:
            print("❌ Installation annulée")
            sys.exit(1)
    
    # 3. Compiler le backend
    if not compile_backend():
        print("❌ Impossible de compiler le backend")
        sys.exit(1)
    
    # 4. Configuration
    if not config_environment():
        print("❌ Erreur de configuration")
        sys.exit(1)
    
    # 5. Créer la BD
    create_database()
    
    # 6. Lancer le serveur
    print("\n✨ Installation terminée avec succès!\n")
    response = input("Voulez-vous lancer le serveur maintenant? (y/n): ")
    if response.lower() == 'y':
        launch_server()
    else:
        print("\nPour lancer le serveur:")
        print("  make run")
        print("  ou: cd backend && ./server")

if __name__ == '__main__':
    main()
