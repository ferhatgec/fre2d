import os

for it in [ f.path for f in os.scandir('./libs/') if f.is_dir()]:
  with open(f'{it}/.gitkeep', 'w') as file_stream:
    pass