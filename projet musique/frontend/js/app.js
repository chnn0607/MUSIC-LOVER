/**
 * MyMusicDNA - Main Application
 * Gestionnaire principal de l'app
 */

// Page titles
const PAGE_TITLES = {
    'home': 'Accueil',
    'search': '🔍 Recherche',
    'favorites': '❤️ Favoris',
    'playlists': '🎶 Playlists',
    'music-dna': '🧬 Music DNA',
    'stats': '📊 Statistiques'
};

/**
 * Change de page
 */
function loadPage(page) {
    checkAuth();

    // Hide all pages
    document.querySelectorAll('.page').forEach(p => {
        p.classList.remove('active');
    });

    // Show selected page
    const pageEl = document.getElementById(`page-${page}`);
    if (pageEl) {
        pageEl.classList.add('active');
    }

    // Update title
    document.getElementById('page-title').textContent = PAGE_TITLES[page] || 'Page';

    // Update nav items
    document.querySelectorAll('.nav-item').forEach(item => {
        item.classList.remove('active');
        if (item.dataset.page === page) {
            item.classList.add('active');
        }
    });

    updateQuickStats();

    // Load page-specific content
    switch (page) {
        case 'search':
            initSearch();
            break;
        case 'favorites':
            loadFavoritesContent();
            break;
        case 'playlists':
            loadPlaylistsContent();
            break;
        case 'music-dna':
            loadMusicDNAContent();
            break;
        case 'stats':
            loadStatsContent();
            break;
    }
}

/**
 * Initialise la recherche
 */
function initSearch() {
    const input = document.getElementById('search-input');
    if (input) {
        input.focus();
    }
}

/**
 * Charge les favoris
 */
async function loadFavoritesContent() {
    const container = document.getElementById('favorites-list');
    container.innerHTML = '<p style="color: rgba(255,255,255,0.7); text-align: center;">Chargement...</p>';
    
    try {
        const data = await apiCall('GET', '/api/favorites');
        if (data && data.length > 0) {
            container.innerHTML = data.map(song => createSongCard(song)).join('');
        } else {
            container.innerHTML = '<p style="color: rgba(255,255,255,0.7); text-align: center;">Pas de favoris pour le moment</p>';
        }
    } catch (error) {
        container.innerHTML = '<p style="color: #ef4444; text-align: center;">Erreur lors du chargement</p>';
    }
}

/**
 * Charge les playlists
 */
async function loadPlaylistsContent() {
    const container = document.getElementById('playlists-list');
    container.innerHTML = '<p style="color: rgba(255,255,255,0.7); text-align: center;">Chargement...</p>';
    
    try {
        const data = await apiCall('GET', '/api/playlists');
        if (data && data.length > 0) {
            container.innerHTML = data.map(playlist => createPlaylistCard(playlist)).join('');
        } else {
            container.innerHTML = '<p style="color: rgba(255,255,255,0.7); text-align: center;">Pas de playlists</p>';
        }
    } catch (error) {
        container.innerHTML = '<p style="color: #ef4444; text-align: center;">Erreur lors du chargement</p>';
    }
}

/**
 * Charge le Music DNA
 */
async function loadMusicDNAContent() {
    const container = document.getElementById('music-dna-result');
    container.innerHTML = '';
}

/**
 * Charge les stats
 */
async function loadStatsContent() {
    const container = document.getElementById('stats-info');
    container.innerHTML = '<p style="color: rgba(255,255,255,0.7); text-align: center;">Chargement des statistiques...</p>';
    
    try {
        const topSongs = await apiCall('GET', '/api/stats/top-songs');
        const topArtists = await apiCall('GET', '/api/stats/top-artists');
        
        container.innerHTML = `
            <div class="stats-section">
                <h3>🎵 Top Chansons</h3>
                <div class="items-container">
                    ${topSongs.map((song, i) => `
                        <div class="song-card">
                            <div style="font-size: 24px; color: #6366f1; margin-bottom: 10px;">#${i+1}</div>
                            <div class="song-title">${song.title}</div>
                            <div class="song-artist">${song.artist}</div>
                        </div>
                    `).join('')}
                </div>
            </div>
            <div class="stats-section" style="margin-top: 30px;">
                <h3>🎤 Top Artistes</h3>
                <div class="items-container">
                    ${topArtists.map((artist, i) => `
                        <div class="song-card">
                            <div style="font-size: 24px; color: #8b5cf6; margin-bottom: 10px;">#${i+1}</div>
                            <div class="song-title">${artist.name}</div>
                        </div>
                    `).join('')}
                </div>
            </div>
        `;
    } catch (error) {
        container.innerHTML = '<p style="color: #ef4444;">Erreur lors du chargement des stats</p>';
    }
}
/**
 * Initialisation au chargement de la page
 */
document.addEventListener('DOMContentLoaded', () => {
    /* Charge le thème */
    loadTheme();

    /* Vérifie l'authentification */
    checkAuth();

    /* Charge la page d'accueil par défaut */
    loadPage('home');
});

/* Raccourci clavier : Ctrl+T pour changer de thème */
document.addEventListener('keydown', (e) => {
    if (e.ctrlKey && e.key === 't') {
        e.preventDefault();
        const themes = ['dark', 'stars', 'love', 'music', 'rock', 'fun'];
        const current = storage.get('theme') || 'dark';
        const index = themes.indexOf(current);
        const next = themes[(index + 1) % themes.length];
        setTheme(next);
    }
});

