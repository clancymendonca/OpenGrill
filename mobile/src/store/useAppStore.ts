import { create } from 'zustand';

interface AppState {
  deviceId: string;
  token: string | null;
  isAuthenticated: boolean;
  setDeviceId: (id: string) => void;
  setToken: (token: string | null) => void;
  logout: () => void;
}

export const useAppStore = create<AppState>((set) => ({
  deviceId: 'aabbccddeeff', // default MAC address
  token: null,
  isAuthenticated: false,
  setDeviceId: (id) => set({ deviceId: id }),
  setToken: (token) => set({ token, isAuthenticated: !!token }),
  logout: () => set({ token: null, isAuthenticated: false })
}));
