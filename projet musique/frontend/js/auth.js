/**
 * MyMusicDNA - Authentication
 * Gestion de l'authentification frontend
 */

const auth = {
    isAuthenticated: () => {
        return !!storage.get('token');
    },

    getCurrentUser: () => {
        return storage.get('user');
    },

    setUser: (user, token) => {
        storage.set('user', user);
        storage.set('token', token);
    },

    logout: () => {
        storage.clear();
        window.location.href = '/';
    }
};

/**
 * Affiche le modal de connexion
 */
function showAuthModal() {
    const modal = document.getElementById('auth-modal');
    if (modal) {
        modal.style.display = 'flex';
    }
}

/**
 * Ferme le modal de connexion
 */
function closeAuthModal() {
    const modal = document.getElementById('auth-modal');
    if (modal) {
        modal.style.display = 'none';
    }
}

/**
 * Bascule entre login et register
 */
function switchTab(tab) {
    const loginForm = document.getElementById('tab-login');
    const registerForm = document.getElementById('tab-register');
    const tabs = document.querySelectorAll('.auth-tab-btn');

    tabs.forEach(t => t.classList.remove('active'));

    if (tab === 'login') {
        loginForm.classList.add('active');
        registerForm.classList.remove('active');
        tabs[0].classList.add('active');
    } else {
        registerForm.classList.add('active');
        loginForm.classList.remove('active');
        tabs[1].classList.add('active');
    }
}

/**
 * Gère la connexion
 */
async function handleLogin() {
    const username = document.getElementById('login-username').value;
    const password = document.getElementById('login-password').value;

    if (!username || !password) {
        showToast('❌ Veuillez remplir tous les champs', 'error');
        return;
    }

    try {
        const response = await apiCall('POST', '/api/auth/login', { username, password });

        if (response && response.token) {
            storage.set('token', response.token);
            storage.set('user', { username });
            showToast('✅ Connexion réussie');
            closeAuthModal();
            setTimeout(() => location.reload(), 500);
        } else {
            showToast('❌ Erreur de connexion', 'error');
        }
    } catch (error) {
        showToast('❌ Erreur de connexion', 'error');
    }
}

/**
 * Gère l'inscription
 */
async function handleRegister() {
    const username = document.getElementById('register-username').value;
    const email = document.getElementById('register-email').value;
    const password = document.getElementById('register-password').value;
    const confirm = document.getElementById('register-password-confirm').value;

    if (!username || !email || !password || !confirm) {
        showToast('❌ Veuillez remplir tous les champs', 'error');
        return;
    }

    if (password !== confirm) {
        showToast('❌ Les mots de passe ne correspondent pas', 'error');
        return;
    }

    if (!validateEmail(email)) {
        showToast('❌ Email invalide', 'error');
        return;
    }

    try {
        const response = await apiCall('POST', '/api/auth/register', { username, email, password });

        if (response && response.message) {
            showToast('✅ Inscription réussie');
            switchTab('login');
            document.getElementById('login-username').value = username;
        } else {
            showToast('❌ Erreur d\'inscription', 'error');
        }
    } catch (error) {
        showToast('❌ Erreur d\'inscription', 'error');
    }
}

/**
 * Gère la déconnexion
 */
function logout() {
    if (confirm('Êtes-vous sûr ?')) {
        storage.clear();
        showToast('👋 À bientôt !');
        setTimeout(() => location.reload(), 500);
    }
}

/**
 * Vérifie l'authentification au chargement
 */
function checkAuth() {
    const token = storage.get('token');
    if (!token) {
        showAuthModal();
    } else {
        const user = storage.get('user');
        if (user) {
            log.success(`Connecté: ${user.username}`);
        }
    }
}
