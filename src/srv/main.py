from pathlib import Path
from tempfile import TemporaryDirectory

from fastapi import FastAPI
from fastapi.staticfiles import StaticFiles

from file_name import FileName
from file_list import FileList
from file_text import FileText
from run_result import RunResult
from run_request import RunRequest
from file_storage import FileStorage
from program_runner import ProgramRunner


# the page with the editor
IDE_DIRECTORY = Path(__file__).resolve().parent.parent / "ide"
# a volume of the container, so the files stay after a new build
FILES_DIRECTORY = Path("/files")

app = FastAPI(title="Yox47")
storage = FileStorage(FILES_DIRECTORY)


@app.get("/files")
def get_list() -> FileList:
    return storage.get_list()


@app.post("/files", status_code=201)
def create_file(file: FileName) -> None:
    storage.create(file.name)


@app.post("/directories", status_code=201)
def create_directory(directory: FileName) -> None:
    storage.create_directory(directory.name)


@app.get("/files/{name:path}")
def read_file(name: str) -> FileText:
    return FileText(text=storage.read(name))


@app.put("/files/{name:path}")
def write_file(name: str, file: FileText) -> None:
    storage.write(name, file.text)


# both of them work for directories too
@app.patch("/files/{name:path}")
def rename_file(name: str, file: FileName) -> None:
    storage.rename(name, file.name)


@app.delete("/files/{name:path}")
def delete_file(name: str) -> None:
    storage.delete(name)


# not async, so a slow program does not stop the other requests
@app.post("/run")
def run(request: RunRequest) -> RunResult:
    code_file = storage.find(request.name)
    # everything made by the compiler is deleted with the directory
    with TemporaryDirectory(prefix="yox47-") as directory:
        return ProgramRunner(request, code_file, Path(directory)).run()


# after all others, because it takes the addresses which are left
app.mount("/", StaticFiles(directory=IDE_DIRECTORY, html=True))
