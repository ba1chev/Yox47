import os
import shutil
from pathlib import Path

from fastapi import HTTPException

from file_list import FileList
from file_text import MAX_TEXT_LENGTH


# in bytes, for one part of the path and for the whole path
MAX_PART_LENGTH = 100
MAX_NAME_LENGTH = 500


# the files in the Explorer, a name is the path from the main directory
class FileStorage:
    def __init__(self, directory: Path) -> None:
        self.directory = directory

    def get_list(self) -> FileList:
        result = FileList()
        for parent, directories, files in os.walk(self.directory):
            # the hidden directories are not visited
            directories[:] = [name for name in directories if self.is_valid_part(name)]
            place = Path(parent).relative_to(self.directory)
            result.directories += [(place / name).as_posix() for name in directories]
            result.files += [(place / name).as_posix() for name in files
                if self.is_valid_part(name)]
        result.files.sort(key=str.lower)
        result.directories.sort(key=str.lower)
        return result

    # an error if there is no such file
    def find(self, name: str) -> Path:
        if not self.is_valid(name) or not (self.directory / name).is_file():
            raise HTTPException(404, f"There is no file '{name}'")
        return self.directory / name

    def find_file_or_directory(self, name: str) -> Path:
        if self.is_valid(name) and (self.directory / name).is_dir():
            return self.directory / name
        return self.find(name)

    def read(self, name: str) -> str:
        path = self.find(name)
        # a program can write files which are too big for the editor
        # one symbol is never more than 4 bytes
        if path.stat().st_size <= MAX_TEXT_LENGTH * 4:
            text = path.read_bytes().decode("utf-8", "replace")
            if len(text) <= MAX_TEXT_LENGTH:
                return text
        raise HTTPException(413, f"The file '{name}' is too big for the editor")

    def write(self, name: str, text: str) -> None:
        self.find(name).write_bytes(text.encode("utf-8"))

    def create(self, name: str) -> None:
        self.prepare_path(name).touch(exist_ok=False)

    def create_directory(self, name: str) -> None:
        self.prepare_path(name).mkdir()

    # moving to another directory is the same
    def rename(self, name: str, new_name: str) -> None:
        path = self.find_file_or_directory(name)
        if name == new_name:
            return
        if new_name.startswith(name + "/"):
            raise HTTPException(400, f"'{name}' cannot be moved in itself")
        path.rename(self.prepare_path(new_name))

    # a directory is deleted with everything in it
    def delete(self, name: str) -> None:
        path = self.find_file_or_directory(name)
        if path.is_dir():
            shutil.rmtree(path)
        else:
            path.unlink()

    # a path which is free, the directories before it are created
    def prepare_path(self, name: str) -> Path:
        if not self.is_valid(name):
            raise HTTPException(400, f"A file cannot have the name '{name}'")
        path = self.directory / name
        if path.exists():
            raise HTTPException(409, f"'{name}' already exists")
        try:
            path.parent.mkdir(parents=True, exist_ok=True)
        except (FileExistsError, NotADirectoryError):
            raise HTTPException(400, f"A file cannot have other files in it: '{name}'")
        return path

    # nothing outside of the directory can be reached
    @staticmethod
    def is_valid(name: str) -> bool:
        return (len(name.encode("utf-8")) <= MAX_NAME_LENGTH and
            all(FileStorage.is_valid_part(part) for part in name.split("/")))

    # without quotes, so it can always be written in a program
    @staticmethod
    def is_valid_part(name: str) -> bool:
        return (name != "" and name.isprintable() and name == name.strip() and
            not name.startswith(".") and not any(symbol in name for symbol in "/\\\"") and
            len(name.encode("utf-8")) <= MAX_PART_LENGTH)
