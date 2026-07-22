-- Tabla de puntajes de ritmo
CREATE TABLE rhythm_scores (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    player_name VARCHAR(100) NOT NULL,
    max_combo INT DEFAULT 0,
    total_score INT NOT NULL,
    timestamp TIMESTAMP WITH TIME ZONE DEFAULT timezone('utc'::text, now())
);
