-- Tabla de puntajes y calibración
CREATE TABLE shooting_scores (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    player_name VARCHAR(100) DEFAULT 'Anon',
    score INT NOT NULL,
    accuracy_percent DECIMAL(5,2),
    timestamp TIMESTAMP WITH TIME ZONE DEFAULT timezone('utc'::text, now())
);

-- Tabla opcional para persistir la calibración geométrica de la cámara
CREATE TABLE calibration_data (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    device_id VARCHAR(50) UNIQUE NOT NULL,
    homography_matrix JSONB NOT NULL,
    updated_at TIMESTAMP WITH TIME ZONE DEFAULT timezone('utc'::text, now())
);
