from pydantic import BaseModel


# the path of a new file or directory, or the new path of an old one
class FileName(BaseModel):
    name: str
