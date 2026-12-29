from pydantic import BaseModel


# the name of a new file or the new name of an old one
class FileName(BaseModel):
    name: str
