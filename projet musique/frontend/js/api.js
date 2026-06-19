/**
 * MyMusicDNA - API Client
 * Communication avec le backend
 */

const API_BASE_URL = 'http://localhost:8080/api';

/**
 * Generic API call function
 */
async function apiCall(method, endpoint, data = null) {
    try {
        const token = storage.get('token');
        const headers = {
            'Content-Type': 'application/json'
        };

        if (token) {
            headers['Authorization'] = `Bearer ${token}`;
        }

        const options = {
            method,
            headers
        };

        if (data) {
            options.body = JSON.stringify(data);
        }

        const response = await fetch(`${API_BASE_URL}${endpoint}`, options);

        if (!response.ok) {
            throw new Error(`Erreur ${response.status}`);
        }

        return await response.json();
    } catch (error) {
        log.error(`${method} ${endpoint}: ${error.message}`);
        throw error;
    }
}

const api = {
    /**
     * GET request
     */
    get: async (endpoint) => {
        try {
            const token = storage.get('token');
            const headers = {
                'Content-Type': 'application/json'
            };

            if (token) {
                headers['Authorization'] = `Bearer ${token}`;
            }

            const response = await fetch(`${API_BASE_URL}${endpoint}`, {
                method: 'GET',
                headers
            });

            if (!response.ok) {
                throw new Error(`Erreur ${response.status}`);
            }

            return await response.json();
        } catch (error) {
            log.error(`GET ${endpoint}: ${error.message}`);
            throw error;
        }
    },

    /**
     * POST request
     */
    post: async (endpoint, data) => {
        try {
            const token = storage.get('token');
            const headers = {
                'Content-Type': 'application/json'
            };

            if (token) {
                headers['Authorization'] = `Bearer ${token}`;
            }

            const response = await fetch(`${API_BASE_URL}${endpoint}`, {
                method: 'POST',
                headers,
                body: JSON.stringify(data)
            });

            if (!response.ok) {
                throw new Error(`Erreur ${response.status}`);
            }

            return await response.json();
        } catch (error) {
            log.error(`POST ${endpoint}: ${error.message}`);
            throw error;
        }
    },

    /**
     * PUT request
     */
    put: async (endpoint, data) => {
        try {
            const token = storage.get('token');
            const headers = {
                'Content-Type': 'application/json',
                'Authorization': `Bearer ${token}`
            };

            const response = await fetch(`${API_BASE_URL}${endpoint}`, {
                method: 'PUT',
                headers,
                body: JSON.stringify(data)
            });

            if (!response.ok) {
                throw new Error(`Erreur ${response.status}`);
            }

            return await response.json();
        } catch (error) {
            log.error(`PUT ${endpoint}: ${error.message}`);
            throw error;
        }
    },

    /**
     * DELETE request
     */
    delete: async (endpoint) => {
        try {
            const token = storage.get('token');
            const headers = {
                'Authorization': `Bearer ${token}`
            };

            const response = await fetch(`${API_BASE_URL}${endpoint}`, {
                method: 'DELETE',
                headers
            });

            if (!response.ok) {
                throw new Error(`Erreur ${response.status}`);
            }

            return await response.json();
        } catch (error) {
            log.error(`DELETE ${endpoint}: ${error.message}`);
            throw error;
        }
    },

    /**
     * Auth endpoints
     */
    auth: {
        register: (username, email, password) =>
            api.post('/auth/register', { username, email, password }),

        login: (username, password) =>
            api.post('/auth/login', { username, password }),

        logout: () => {
            storage.remove('token');
            storage.remove('user');
        }
    },

    /**
     * Music endpoints
     */
    music: {
        search: (query) =>
            api.get(`/music/search?q=${encodeURIComponent(query)}`),

        getDetails: (songId) =>
            api.get(`/music/song/${songId}`),

        getRecommendations: (songId) =>
            api.get(`/music/recommendations/${songId}`)
    },

    /**
     * Favorites endpoints
     */
    favorites: {
        get: () => api.get('/favorites'),
        add: (song) => api.post('/favorites', song),
        remove: (songId) => api.delete(`/favorites/${songId}`)
    },

    /**
     * Music DNA endpoints
     */
    musicDna: {
        get: () => api.get('/music-dna'),
        generate: () => api.post('/music-dna/generate', {})
    },

    /**
     * Stats endpoints
     */
    stats: {
        topSongs: () => api.get('/stats/top-songs'),
        topArtists: () => api.get('/stats/top-artists'),
        userCount: () => api.get('/stats/user-count')
    }
};

log.success('API Client initialized');
