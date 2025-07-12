import numpy as np

def load_data_from_txt(file_path):
    return np.loadtxt(file_path, dtype=int)

def augment_with_noise(data, num_augmented, noise_range):
    augmented_data = []

    for row in data:
       # augmented_data.append(row)  
        for _ in range(num_augmented):
            noise = np.random.randint(-noise_range, noise_range + 1, size=row.shape)
            noisy_row = row + noise
            # Giới hạn không âm
            noisy_row = np.clip(noisy_row, 0, None)
            augmented_data.append(noisy_row)
       # augmented_data.append(np.zeros_like(row))
    return np.array(augmented_data, dtype=int)

def augment_by_repeating(data, num_augmented=5):
    augmented_data = []

    for row in data:
        augmented_data.append(row)  # Giữ dòng gốc
        for _ in range(num_augmented):
            augmented_data.append(row.copy())  # Thêm bản sao dòng gốc
        # augmented_data.append(np.zeros_like(row))

    return np.array(augmented_data, dtype=int)

def save_data_to_txt(data, file_path):
    np.savetxt(file_path, data, fmt="%d")

# === main ===
file = "test"
for index in range(15):
    if index > 9:
        inputx_file = f"{file}x_{index}_v2.txt"
        outputx_file = f"{file}x_noise_added_{index}_v2.txt"
        inputy_file = f"{file}y_{index}_v2.txt"
        outputy_file = f"{file}y_noise_added_{index}_v2.txt"
    else:
        inputx_file = f"{file}x_0{index}_v2.txt"
        outputx_file = f"{file}x_noise_added_0{index}_v2.txt"
        inputy_file = f"{file}y_0{index}_v2.txt"
        outputy_file = f"{file}y_noise_added_0{index}_v2.txt"
    originalx_data = load_data_from_txt(inputx_file)
    originaly_data = load_data_from_txt(inputy_file)
    augmentedx_data = augment_with_noise(originalx_data, num_augmented=6, noise_range=12)
    augmentedy_data = augment_by_repeating(originaly_data, num_augmented=5)
    save_data_to_txt(augmentedx_data, outputx_file)
    save_data_to_txt(augmentedy_data, outputy_file)
    print(f"✅ data test x is created and saved in '{outputx_file}' with {augmentedx_data.shape[0]} row.")
    print(f"✅ data test y is created and saved in '{outputy_file}' with {augmentedy_data.shape[0]} row.")
file = "train"
for index in range(15):
    if index > 9:
        inputx_file = f"{file}x_{index}_v2.txt"
        outputx_file = f"{file}x_noise_added_{index}_v2.txt"
        inputy_file = f"{file}y_{index}_v2.txt"
        outputy_file = f"{file}y_noise_added_{index}_v2.txt"
    else:
        inputx_file = f"{file}x_0{index}_v2.txt"
        outputx_file = f"{file}x_noise_added_0{index}_v2.txt"
        inputy_file = f"{file}y_0{index}_v2.txt"
        outputy_file = f"{file}y_noise_added_0{index}_v2.txt"
    originalx_data = load_data_from_txt(inputx_file)
    originaly_data = load_data_from_txt(inputy_file)
    augmentedx_data = augment_with_noise(originalx_data, num_augmented=6, noise_range=1)
    augmentedy_data = augment_by_repeating(originaly_data, num_augmented=5)
    save_data_to_txt(augmentedx_data, outputx_file)
    save_data_to_txt(augmentedy_data, outputy_file)
    print(f"✅ data train x is created and saved in '{outputx_file}' with {augmentedx_data.shape[0]} row.")
    print(f"✅ data train y is created and saved in '{outputy_file}' with {augmentedy_data.shape[0]} row.")


