/**
 * MyMusicDNA - UI Management
 * Gestion des interactions UI
 */

/**
 * Définit le thème
 */
function setTheme(theme) {
    document.body.className = `theme-${theme}`;
    storage.set('theme', theme);
    showToast(`🎨 Thème ${theme} appliqué`);
}

/**
 * Charge le thème sauvegardé
 */
function loadTheme() {
    const theme = storage.get('theme') || 'dark';
    setTheme(theme);
}

/**
 * Crée une carte de chanson
 */
function createSongCard(song) {
    return `
        <div class="song-card" onclick="viewSongDetails('${song.id}')">
            <div class="song-title">🎵 ${truncateText(song.title, 30)}</div>
            <div class="song-artist">🎤 ${truncateText(song.artist, 25)}</div>
            <div class="song-genre">${song.genre || 'Genre'}</div>
            <div class="song-actions">
                <button class="btn btn-secondary" style="flex: 1; font-size: 0.9rem;" onclick="toggleFavorite('${song.id}'); event.stopPropagation();">
                    ❤️ Favoris
                </button>
            </div>
        </div>
    `;
}

/**
 * Crée une carte de playlist
 */
function createPlaylistCard(playlist) {
    return `
        <div class="card playlist-card" onclick="viewPlaylist(${playlist.id})">
            <div class="card-title">🎶 ${truncateText(playlist.name, 30)}</div>
            <div class="card-subtitle">
                ${playlist.songs} chanson${playlist.songs > 1 ? 's' : ''}
            </div>
            <button class="btn btn-secondary" style="width: 100%; margin-top: 1rem; font-size: 0.9rem;" onclick="deletePlaylist(${playlist.id}); event.stopPropagation();">
                🗑️ Supprimer
            </button>
        </div>
    `;
}

/**
 * Crée une liste d'artistes
 */
function createArtistCard(artist) {
    return `
        <div class="card artist-card">
            <div class="card-title">🎤 ${truncateText(artist.artist, 30)}</div>
            <div class="card-subtitle">${artist.searches || artist.count} résultats</div>
        </div>
    `;
}

/**
 * Affiche les statistiques
 */
function displayStats(stats) {
    let html = '<div class="grid">';

    if (stats.songs && stats.songs.length > 0) {
        html += '<div style="grid-column: 1 / -1;"><h2>🎵 Top Chansons</h2></div>';
        stats.songs.forEach(song => {
            html += `
                <div class="list-item">
                    <div>
                        <div class="list-item-title">${song.title}</div>
                        <div class="list-item-subtitle">🎤 ${song.artist}</div>
                    </div>
                    <div>${song.searches || song.count} 🔍</div>
                </div>
            `;
        });
    }

    if (stats.artists && stats.artists.length > 0) {
        html += '<div style="grid-column: 1 / -1; margin-top: 2rem;"><h2>🎤 Top Artistes</h2></div>';
        stats.artists.forEach(artist => {
            html += createArtistCard(artist);
        });
    }

    html += '</div>';
    return html;
}

/**
 * Affiche le Music DNA
 */
function displayMusicDNA(dna) {
    if (!dna) {
        return '<p>Pas de Music DNA généré yet. <button class="btn btn-primary" onclick="generateMusicDNA()">Générer</button></p>';
    }

    return `
        <div class="card" style="grid-column: 1 / -1; font-size: 1.1rem; padding: 2rem;">
            <h2>🧬 Votre Music DNA</h2>
            <div style="margin-top: 2rem; line-height: 1.8;">
                <p><strong>Personnalité:</strong> ${dna.personality}</p>
                <p><strong>Genres:</strong> ${dna.genres}</p>
                <p><strong>Humeur:</strong> ${dna.mood}</p>
                <p><strong>Description:</strong> ${dna.description}</p>
            </div>
            <button class="btn btn-primary" style="margin-top: 1.5rem;" onclick="generateMusicDNA()">
                🔄 Régénérer
            </button>
        </div>
    `;
}

/**
 * Met à jour les stats rapides
 */
async function updateQuickStats() {
    try {
        const favorites = await apiCall('GET', '/api/favorites');
        const playlists = await apiCall('GET', '/api/playlists');
        
        const favEl = document.getElementById('stat-favorites');
        const playEl = document.getElementById('stat-playlists');
        
        if (favEl) favEl.textContent = (favorites && favorites.length) || 0;
        if (playEl) playEl.textContent = (playlists && playlists.length) || 0;
    } catch (error) {
        log.warn('Impossible de charger les stats');
    }
}

/**
 * Affiche/cache un élément
 */
function toggle(elementId) {
    const element = document.getElementById(elementId);
    if (element) {
        element.classList.toggle('hidden');
    }
}

/**
 * Crée une barre de progression
 */
function createProgressBar(current, total) {
    const percentage = (current / total) * 100;
    return `
        <div style="width: 100%; height: 8px; background-color: var(--bg-tertiary); border-radius: 4px; overflow: hidden;">
            <div style="width: ${percentage}%; height: 100%; background-color: var(--accent-color); transition: width 0.3s ease;"></div>
        </div>
    `;
}

/**
 * Modal de confirmation
 */
function confirmAction(message, onConfirm) {
    if (confirm(message)) {
        onConfirm();
    }
}

/**
 * Crée un spinner de chargement
 */
function createLoader() {
    return `
        <div style="text-align: center; padding: 2rem;">
            <div style="display: inline-block; animation: pulse 1.5s ease-in-out infinite;">
                ⏳ Chargement...
            </div>
        </div>
    `;
}
