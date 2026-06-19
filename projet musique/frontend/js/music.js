/**
 * MyMusicDNA - Music Functions
 * Gestion de la musique
 */

/**
 * Recherche une chanson
 */
async function searchMusic(query) {
    const input = document.getElementById('search-input');
    if (input && !query) {
        query = input.value;
    }
    
    if (!query || query.trim().length === 0) {
        showToast('❌ Veuillez entrer une recherche', 'error');
        return;
    }

    const results = document.getElementById('search-results');
    if (!results) return;
    
    results.innerHTML = '<p style="color: rgba(255,255,255,0.7); text-align: center;">Chargement...</p>';

    try {
        const data = await apiCall('GET', `/api/music/search?q=${encodeURIComponent(query)}`);
        
        if (data && data.length > 0) {
            results.innerHTML = data.map(song => createSongCard(song)).join('');
        } else {
            results.innerHTML = '<p style="color: rgba(255,255,255,0.7); text-align: center;">Aucun résultat</p>';
        }
    } catch (error) {
        results.innerHTML = '<p style="color: #ef4444; text-align: center;">Erreur lors de la recherche</p>';
        showToast('❌ Erreur de recherche', 'error');
    }
}

/**
 * Debounced search function for use in HTML event handlers
 */
const debouncedSearchMusic = debounce(searchMusic, 300);

/**
 * Affiche les détails d'une chanson
 */
async function viewSongDetails(songId) {
    const content = document.getElementById('mainContent');
    content.innerHTML = createLoader();

    try {
        const song = await apiCall('GET', `/api/music/song/${songId}`);
        const recommendations = await apiCall('GET', `/api/music/recommendations/${songId}`);

        let html = `
            <div class="card" style="grid-column: 1 / -1;">
                <h2>🎵 ${song.title}</h2>
                <div style="margin: 1rem 0;">
                    <p><strong>Artiste:</strong> ${song.artist}</p>
                    <p><strong>Album:</strong> ${song.album}</p>
                    <p><strong>Genre:</strong> ${song.genre}</p>
                    <p><strong>Année:</strong> ${song.year}</p>
                </div>
                <button class="btn btn-primary" onclick="toggleFavorite('${song.id}')">
                    ❤️ Ajouter aux favoris
                </button>
            </div>

            <h3 style="margin-top: 2rem;">🎧 Recommandations similaires</h3>
            <div class="grid">
        `;

        if (recommendations.length > 0) {
            recommendations.forEach(rec => {
                html += createSongCard(rec);
            });
        }

        html += '</div>';
        content.innerHTML = html;
    } catch (error) {
        content.innerHTML = '<p>❌ Erreur lors du chargement des détails</p>';
    }
}

/**
 * Bascule le favori
 */
async function toggleFavorite(songId) {
    try {
        const isFavorite = await api.favorites.get();
        const exists = isFavorite.some(f => f.id === songId);

        if (exists) {
            await api.favorites.remove(songId);
            showToast('💔 Retiré des favoris');
        } else {
            await api.favorites.add({
                song_id: songId,
                title: 'Song ' + songId,
                artist: 'Artist'
            });
            showToast('❤️ Ajouté aux favoris');
        }

        updateQuickStats();
    } catch (error) {
        showToast('❌ Erreur', 'error');
    }
}

/**
 * Affiche les favoris
 */
async function viewFavorites() {
    const content = document.getElementById('mainContent');
    content.innerHTML = createLoader();

    try {
        const favorites = await api.favorites.get();

        let html = `
            <h2>❤️ Mes Favoris (${favorites.length})</h2>
            <div class="grid">
        `;

        if (favorites.length > 0) {
            favorites.forEach(fav => {
                html += `
                    <div class="card">
                        <div class="card-title">🎵 ${truncateText(fav.title, 30)}</div>
                        <div class="card-subtitle">🎤 ${truncateText(fav.artist, 25)}</div>
                        <button class="btn btn-secondary" style="width: 100%; margin-top: 1rem; font-size: 0.9rem;" onclick="api.favorites.remove('${fav.id}'); updateQuickStats(); viewFavorites();">
                            🗑️ Supprimer
                        </button>
                    </div>
                `;
            });
        } else {
            html += '<p>Aucun favori pour le moment</p>';
        }

        html += '</div>';
        content.innerHTML = html;
    } catch (error) {
        content.innerHTML = '<p>❌ Erreur lors du chargement des favoris</p>';
    }
}

/**
 * Affiche les playlists
 */
async function viewPlaylists() {
    const content = document.getElementById('mainContent');
    content.innerHTML = createLoader();

    try {
        // Simulation de données
        const playlists = [
            { id: 1, name: 'Mes Favoris Pop', songs: 15 },
            { id: 2, name: 'Chill Vibes', songs: 23 },
            { id: 3, name: 'Focus Music', songs: 8 }
        ];

        let html = `
            <h2>🎶 Mes Playlists</h2>
            <button class="btn btn-primary" style="margin-bottom: 2rem;" onclick="createPlaylist()">
                ➕ Créer une playlist
            </button>
            <div class="grid">
        `;

        if (playlists.length > 0) {
            playlists.forEach(pl => {
                html += createPlaylistCard(pl);
            });
        } else {
            html += '<p>Aucune playlist créée</p>';
        }

        html += '</div>';
        content.innerHTML = html;
    } catch (error) {
        content.innerHTML = '<p>❌ Erreur lors du chargement des playlists</p>';
    }
}

/**
 * Crée une playlist
 */
function createPlaylist() {
    const name = prompt('🎶 Nom de la playlist:');
    if (name) {
        showToast('✅ Playlist créée: ' + name);
        viewPlaylists();
    }
}

/**
 * Affiche une playlist
 */
function viewPlaylist(id) {
    showToast('🎶 Playlist ' + id);
}

/**
 * Supprime une playlist
 */
function deletePlaylist(id) {
    confirmAction('Êtes-vous sûr?', () => {
        showToast('🗑️ Playlist supprimée');
        viewPlaylists();
    });
}

/**
 * Génère Music DNA
 */
async function generateMusicDNA() {
    const content = document.getElementById('mainContent');
    content.innerHTML = createLoader();

    try {
        const result = await api.musicDna.generate();
        loadPage('music-dna');
    } catch (error) {
        showToast('❌ Erreur de génération', 'error');
        loadPage('home');
    }
}

/**
 * Affiche Music DNA
 */
async function viewMusicDNA() {
    const content = document.getElementById('mainContent');
    content.innerHTML = createLoader();

    try {
        const dna = await api.musicDna.get();

        let html = `
            <h2>🧬 Votre Music DNA</h2>
            <div class="grid">
        `;

        if (dna) {
            html += displayMusicDNA(dna);
        } else {
            html += `
                <div class="card" style="grid-column: 1 / -1;">
                    <p>Vous n'avez pas encore généré votre Music DNA</p>
                    <button class="btn btn-primary" onclick="generateMusicDNA()">
                        🧬 Générer mon Music DNA
                    </button>
                </div>
            `;
        }

        html += '</div>';
        content.innerHTML = html;
    } catch (error) {
        content.innerHTML = '<p>❌ Erreur lors du chargement</p>';
    }
}
