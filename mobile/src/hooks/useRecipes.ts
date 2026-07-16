import { useQuery, useMutation, useQueryClient } from '@tanstack/react-query';
import { api } from '../services/api';
import { useAppStore } from '../store/useAppStore';

export interface RecipeData {
  id?: number;
  name: string;
  target_temp: number;
  cooking_duration: number;
  flip_interval: number;
  cooking_height: number;
  is_custom?: boolean;
}

export function useRecipes() {
  const queryClient = useQueryClient();
  const token = useAppStore((state) => state.token);

  const recipesQuery = useQuery<RecipeData[]>({
    queryKey: ['recipes'],
    queryFn: async () => {
      try {
        return await api.get<RecipeData[]>('/recipes', token);
      } catch (err) {
        // Fallback default recipe lists for offline simulation
        return [
          { name: "Chicken", target_temp: 74, cooking_duration: 900, flip_interval: 300, cooking_height: 50, is_custom: false },
          { name: "Fish", target_temp: 63, cooking_duration: 450, flip_interval: 150, cooking_height: 50, is_custom: false },
          { name: "Paneer", target_temp: 60, cooking_duration: 360, flip_interval: 120, cooking_height: 50, is_custom: false },
          { name: "Vegetables", target_temp: 65, cooking_duration: 300, flip_interval: 100, cooking_height: 90, is_custom: false }
        ];
      }
    }
  });

  const createRecipeMutation = useMutation<RecipeData, Error, RecipeData>({
    mutationFn: async (newRecipe) => {
      return await api.post<RecipeData>('/recipes', newRecipe, token);
    },
    onSuccess: () => {
      // Invalidate cache query keys on success to trigger refetch
      queryClient.invalidateQueries({ queryKey: ['recipes'] });
    }
  });

  return {
    recipes: recipesQuery.data || [],
    isLoading: recipesQuery.isLoading,
    isError: recipesQuery.isError,
    createRecipe: createRecipeMutation.mutate,
    isCreating: createRecipeMutation.isPending
  };
}
