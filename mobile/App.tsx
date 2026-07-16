import React, { useState } from 'react';
import { StyleSheet, Text, View, SafeAreaView, ScrollView, TouchableOpacity, ActivityIndicator } from 'react-native';
import { QueryClient, QueryClientProvider } from '@tanstack/react-query';
import { useAppStore } from './src/store/useAppStore';
import { useDiagnostics } from './src/hooks/useDiagnostics';
import { useAnalytics } from './src/hooks/useAnalytics';
import { useRecipes } from './src/hooks/useRecipes';

// Initialize TanStack Query Client
const queryClient = new QueryClient();

function MainAppContent() {
  const [activeScreen, setActiveScreen] = useState<string>('Dashboard');
  
  // Zustand Store parameters
  const { deviceId, token, isAuthenticated, setToken } = useAppStore();
  
  // TanStack Query selectors
  const { data: diagnostics, isLoading: loadingDiag } = useDiagnostics();
  const { data: analytics, isLoading: loadingAnalytics } = useAnalytics();
  const { recipes, isLoading: loadingRecipes } = useRecipes();

  const handleSimulatedLogin = () => {
    // Authenticate client session
    setToken("simulated_jwt_user_key");
  };

  const renderScreen = () => {
    switch (activeScreen) {
      case 'Dashboard':
        return (
          <View style={styles.card}>
            <Text style={styles.cardTitle}>Live Dashboard</Text>
            <View style={styles.row}>
              <Text style={styles.label}>Left Temperature:</Text>
              <Text style={styles.value}>76.5 °C</Text>
            </View>
            <View style={styles.row}>
              <Text style={styles.label}>Right Temperature:</Text>
              <Text style={styles.value}>74.8 °C</Text>
            </View>
            <View style={styles.row}>
              <Text style={styles.label}>Grill Height State:</Text>
              <Text style={styles.value}>MID (50° Angle)</Text>
            </View>
            <View style={styles.row}>
              <Text style={styles.label}>Status:</Text>
              <Text style={styles.online}>CONNECTED</Text>
            </View>
            {!isAuthenticated && (
              <TouchableOpacity style={styles.loginButton} onPress={handleSimulatedLogin}>
                <Text style={styles.loginButtonText}>LOGIN TO ACCOUNT</Text>
              </TouchableOpacity>
            )}
          </View>
        );
      case 'Device List':
        return (
          <View style={styles.card}>
            <Text style={styles.cardTitle}>Registered Devices</Text>
            <TouchableOpacity style={styles.deviceRow}>
              <Text style={styles.deviceName}>OpenGrill Pro (Home Grill)</Text>
              <Text style={styles.deviceMac}>{deviceId}</Text>
            </TouchableOpacity>
          </View>
        );
      case 'Live Cooking':
        return (
          <View style={styles.card}>
            <Text style={styles.cardTitle}>Active Cook Sequence</Text>
            <Text style={styles.timer}>08:45</Text>
            <Text style={styles.subtitle}>Current Stage: Preheating (Target: 74°C)</Text>
            <TouchableOpacity style={styles.stopButton}>
              <Text style={styles.stopText}>EMERGENCY STOP</Text>
            </TouchableOpacity>
          </View>
        );
      case 'Cook History':
        return (
          <View style={styles.card}>
            <Text style={styles.cardTitle}>Session History</Text>
            <View style={styles.historyItem}>
              <Text style={styles.historyText}>Chicken Session - 12 mins</Text>
              <Text style={styles.historyRating}>Rating: Perfect (★★★★★)</Text>
            </View>
            <View style={styles.historyItem}>
              <Text style={styles.historyText}>Smoked Ribs - 4 hours</Text>
              <Text style={styles.historyRating}>Rating: Slightly Dry (★★★★☆)</Text>
            </View>
          </View>
        );
      case 'Analytics':
        return (
          <View style={styles.card}>
            <Text style={styles.cardTitle}>Cooking Insights & Stats</Text>
            {loadingAnalytics ? (
              <ActivityIndicator size="small" color="#ff7a00" />
            ) : (
              analytics && (
                <>
                  <Text style={styles.statLabel}>Avg Cook Duration: <Text style={styles.statVal}>{analytics.avg_cooking_time_seconds / 60} mins</Text></Text>
                  <Text style={styles.statLabel}>Fav Preset: <Text style={styles.statVal}>{analytics.most_used_recipe}</Text></Text>
                  <Text style={styles.statLabel}>Success rate: <Text style={styles.statVal}>{analytics.success_rate}%</Text></Text>
                  <Text style={styles.statLabel}>Total Cook Time: <Text style={styles.statVal}>{analytics.total_cook_hours.toFixed(1)} hours</Text></Text>
                </>
              )
            )}
          </View>
        );
      case 'Recipes':
        return (
          <View style={styles.card}>
            <Text style={styles.cardTitle}>Recipe Builder (Engine presets)</Text>
            {loadingRecipes ? (
              <ActivityIndicator size="small" color="#ff7a00" />
            ) : (
              recipes.map((r, index) => (
                <View key={index} style={styles.recipeItem}>
                  <Text style={styles.recipeName}>{r.name} (Target: {r.target_temp}°C, Time: {r.cooking_duration / 60}m)</Text>
                </View>
              ))
            )}
          </View>
        );
      case 'Diagnostics':
        return (
          <View style={styles.card}>
            <Text style={styles.cardTitle}>Hardware Health Diagnostics</Text>
            {loadingDiag ? (
              <ActivityIndicator size="small" color="#ff7a00" />
            ) : (
              diagnostics && (
                <>
                  <Text style={styles.labelVal}>WiFi: <Text style={styles.valueText}>{diagnostics.wifi_strength}</Text></Text>
                  <Text style={styles.labelVal}>RAM: <Text style={styles.valueText}>{diagnostics.memory_usage}</Text></Text>
                  <Text style={styles.labelVal}>Flash: <Text style={styles.valueText}>{diagnostics.flash_usage}</Text></Text>
                  <Text style={styles.labelVal}>CPU: <Text style={styles.valueText}>{diagnostics.cpu_freq}</Text></Text>
                  <Text style={styles.labelVal}>Sensors: <Text style={styles.valueText}>{diagnostics.sensor_status}</Text></Text>
                  <Text style={styles.labelVal}>Motor wear: <Text style={styles.valueText}>{diagnostics.motor_hours.toFixed(2)} Hrs</Text></Text>
                  <Text style={styles.labelVal}>Cooks tally: <Text style={styles.valueText}>{diagnostics.cooks_count}</Text></Text>
                </>
              )
            )}
          </View>
        );
      case 'Settings':
        return (
          <View style={styles.card}>
            <Text style={styles.cardTitle}>App Configurations</Text>
            <Text style={styles.labelVal}>Active MAC: <Text style={styles.valueText}>{deviceId}</Text></Text>
            <Text style={styles.labelVal}>Cloud Server: <Text style={styles.valueText}>http://localhost:8000/api/v1</Text></Text>
          </View>
        );
      case 'Firmware':
        return (
          <View style={styles.card}>
            <Text style={styles.cardTitle}>Firmware Updates</Text>
            <Text style={styles.labelVal}>Current Version: <Text style={styles.valueText}>1.0.0</Text></Text>
            <Text style={styles.labelVal}>Status: <Text style={styles.greenText}>Up to Date</Text></Text>
            <TouchableOpacity style={styles.updateButton}>
              <Text style={styles.updateText}>CHECK FOR UPDATE</Text>
            </TouchableOpacity>
          </View>
        );
    }
  };

  return (
    <SafeAreaView style={styles.container}>
      <View style={styles.header}>
        <Text style={styles.headerTitle}>OpenGrill Mobile (TS/Zustand/Query)</Text>
      </View>
      <ScrollView contentContainerStyle={styles.navBar} horizontal showsHorizontalScrollIndicator={false}>
        {['Dashboard', 'Device List', 'Live Cooking', 'Cook History', 'Analytics', 'Recipes', 'Diagnostics', 'Settings', 'Firmware'].map((screen) => (
          <TouchableOpacity
            key={screen}
            style={[styles.navItem, activeScreen === screen && styles.navItemActive]}
            onPress={() => setActiveScreen(screen)}
          >
            <Text style={[styles.navText, activeScreen === screen && styles.navTextActive]}>{screen}</Text>
          </TouchableOpacity>
        ))}
      </ScrollView>
      <View style={styles.content}>
        {renderScreen()}
      </View>
    </SafeAreaView>
  );
}

export default function App() {
  return (
    <QueryClientProvider client={queryClient}>
      <MainAppContent />
    </QueryClientProvider>
  );
}

const styles = StyleSheet.create({
  container: { flex: 1, backgroundColor: '#121212' },
  header: { padding: 16, backgroundColor: '#1a1a1a', borderBottomWidth: 1, borderColor: '#333' },
  headerTitle: { color: '#ff7a00', fontSize: 18, fontWeight: 'bold', textAlign: 'center' },
  navBar: { paddingVertical: 10, paddingHorizontal: 5, maxHeight: 55, backgroundColor: '#181818' },
  navItem: { paddingHorizontal: 12, paddingVertical: 6, marginHorizontal: 4, borderRadius: 16, backgroundColor: '#2a2a2a', height: 32 },
  navItemActive: { backgroundColor: '#ff7a00' },
  navText: { color: '#aaa', fontSize: 13, fontWeight: 'bold' },
  navTextActive: { color: '#fff' },
  content: { flex: 1, padding: 16 },
  card: { padding: 20, borderRadius: 12, backgroundColor: '#1a1a1a', borderWidth: 1, borderColor: '#333' },
  cardTitle: { color: '#fff', fontSize: 18, fontWeight: 'bold', marginBottom: 15, borderBottomWidth: 1, borderColor: '#333', paddingBottom: 5 },
  row: { flexDirection: 'row', justifyContent: 'space-between', marginVertical: 8 },
  label: { color: '#aaa', fontSize: 14 },
  value: { color: '#fff', fontSize: 14, fontWeight: 'bold' },
  online: { color: '#00ff66', fontSize: 14, fontWeight: 'bold' },
  deviceRow: { padding: 12, borderRadius: 8, backgroundColor: '#2a2a2a', marginVertical: 5 },
  deviceName: { color: '#fff', fontSize: 15, fontWeight: 'bold' },
  deviceMac: { color: '#888', fontSize: 12, marginTop: 4 },
  timer: { color: '#ff7a00', fontSize: 48, fontWeight: 'bold', textAlign: 'center', marginVertical: 20 },
  subtitle: { color: '#aaa', fontSize: 14, textAlign: 'center', marginBottom: 20 },
  stopButton: { backgroundColor: '#ff3b30', padding: 12, borderRadius: 8, alignItems: 'center' },
  stopText: { color: '#fff', fontWeight: 'bold', fontSize: 16 },
  historyItem: { padding: 12, borderBottomWidth: 1, borderColor: '#333' },
  historyText: { color: '#fff', fontSize: 14 },
  historyRating: { color: '#ffcc00', fontSize: 12, marginTop: 4 },
  statLabel: { color: '#aaa', fontSize: 15, marginVertical: 8 },
  statVal: { color: '#fff', fontWeight: 'bold' },
  recipeItem: { padding: 12, borderBottomWidth: 1, borderColor: '#333' },
  recipeName: { color: '#fff' },
  labelVal: { color: '#aaa', fontSize: 14, marginVertical: 6 },
  valueText: { color: '#fff', fontWeight: 'bold' },
  greenText: { color: '#00ff66', fontWeight: 'bold' },
  updateButton: { backgroundColor: '#ff7a00', padding: 12, borderRadius: 8, alignItems: 'center', marginTop: 20 },
  updateText: { color: '#fff', fontWeight: 'bold' },
  loginButton: { backgroundColor: '#2a2a2a', padding: 12, borderRadius: 8, alignItems: 'center', marginTop: 20, borderWidth: 1, borderColor: '#ff7a00' },
  loginButtonText: { color: '#ff7a00', fontWeight: 'bold' }
});
