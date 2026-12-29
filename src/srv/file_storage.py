from pathlib import Path

from fastapi import HTTPException

from file_text import MAX_TEXT_LENGTH


# in bytes
MAX_NAME_LENGTH = 100


# the files in the Explorer, all of them are in one directory
class FileStorage:
    def __init__(self, directory: Path) -> None:
        self.directory = directory

    def get_names(self) -> list[str]:
        names = [path.name for path in self.directory.iterdir()
            if path.is_file() and self.is_valid(path.name)]
        return sorted(names, key=str.lower)

    # an error if there is no such file
    def find(self, name: str) -> Path:
        if not self.is_valid(name) or not (self.directory / name).is_file():
            raise HTTPException(404, f"There is no file '{name}'")
        return self.directory / name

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
        self.get_free_path(name).touch(exist_ok=False)

    def rename(self, name: str, new_name: str) -> None:
        path = self.find(name)
        if name != new_name:
            path.rename(self.get_free_path(new_name))

    def delete(self, name: str) -> None:
        self.find(name).unlink()

    def get_free_path(self, name: str) -> Path:
        if not self.is_valid(name):
            raise HTTPException(400, f"A file cannot have the name '{name}'")
        path = self.directory / name
        if path.exists():
            raise HTTPException(409, f"The file '{name}' already exists")
        return path

    # only a simple name, so nothing outside of the directory can be reached
    # and without quotes, so it can always be written in a program
    @staticmethod
    def is_valid(name: str) -> bool:
        return (name != "" and name.isprintable() and name == name.strip() and
            not name.startswith(".") and not any(symbol in name for symbol in "/\\\"") and
            len(name.encode("utf-8")) <= MAX_NAME_LENGTH)
