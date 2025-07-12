import os

def merge_file_trainx(folder_path='.', file_output='trainx.txt'):
    with open(file_output, 'w', encoding='utf-8') as f_out:
        for filename in sorted(os.listdir(folder_path)):
            if filename.startswith('trainx_noise_added_') and filename.endswith('.txt'):
                filepath = os.path.join(folder_path, filename)
                with open(filepath, 'r', encoding='utf-8') as f_in:
                    f_out.write(f_in.read())
def merge_file_trainy(folder_path='.', file_output='trainy.txt'):
    with open(file_output, 'w', encoding='utf-8') as f_out:
        for filename in sorted(os.listdir(folder_path)):
            if filename.startswith('trainy_noise_added_') and filename.endswith('.txt'):
                filepath = os.path.join(folder_path, filename)
                with open(filepath, 'r', encoding='utf-8') as f_in:
                    f_out.write(f_in.read())
def merge_file_testx(folder_path='.', file_output='testx.txt'):
    with open(file_output, 'w', encoding='utf-8') as f_out:
        for filename in sorted(os.listdir(folder_path)):
            if filename.startswith('testx_noise_added_') and filename.endswith('.txt'):
                filepath = os.path.join(folder_path, filename)
                with open(filepath, 'r', encoding='utf-8') as f_in:
                    f_out.write(f_in.read())
def merge_file_testy(folder_path='.', file_output='testy.txt'):
    with open(file_output, 'w', encoding='utf-8') as f_out:
        for filename in sorted(os.listdir(folder_path)):
            if filename.startswith('testy_noise_added_') and filename.endswith('.txt'):
                filepath = os.path.join(folder_path, filename)
                with open(filepath, 'r', encoding='utf-8') as f_in:
                    f_out.write(f_in.read())
merge_file_trainx()
merge_file_trainy()
merge_file_testx()
merge_file_testy()