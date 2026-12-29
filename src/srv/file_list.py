from pydantic import BaseModel


# everything in the Explorer, the names are paths like lib/geometry.yox
class FileList(BaseModel):
    files: list[str] = []
    directories: list[str] = []
