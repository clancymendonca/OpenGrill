const BASE_URL = 'http://localhost:8000/api/v1';

export const api = {
  get: async <T>(endpoint: string, token?: string | null): Promise<T> => {
    const headers: Record<string, string> = {
      'Content-Type': 'application/json',
    };
    if (token) {
      headers['Authorization'] = `Bearer ${token}`;
    }

    const response = await fetch(`${BASE_URL}${endpoint}`, {
      method: 'GET',
      headers: headers
    });
    if (!response.ok) {
      throw new Error(`HTTP GET error: ${response.status}`);
    }
    return await response.json() as T;
  },

  post: async <T>(endpoint: string, data: any, token?: string | null): Promise<T> => {
    const headers: Record<string, string> = {
      'Content-Type': 'application/json',
    };
    if (token) {
      headers['Authorization'] = `Bearer ${token}`;
    }

    const response = await fetch(`${BASE_URL}${endpoint}`, {
      method: 'POST',
      headers: headers,
      body: JSON.stringify(data)
    });
    if (!response.ok) {
      throw new Error(`HTTP POST error: ${response.status}`);
    }
    return await response.json() as T;
  }
};
