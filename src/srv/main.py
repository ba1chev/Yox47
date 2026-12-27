from pathlib import Path
from tempfile import TemporaryDirectory

from fastapi import FastAPI
from fastapi.staticfiles import StaticFiles

from run_result import RunResult
from run_request import RunRequest
from program_runner import ProgramRunner


# the page with the editor
IDE_DIRECTORY = Path(__file__).resolve().parent.parent / "ide"

app = FastAPI(title="Yox47")


# not async, so a slow program does not stop the other requests
@app.post("/run")
def run(request: RunRequest) -> RunResult:
    # everything made by the program is deleted with the directory
    with TemporaryDirectory(prefix="yox47-") as directory:
        return ProgramRunner(request, Path(directory)).run()


# after /run, because it takes all other addresses
app.mount("/", StaticFiles(directory=IDE_DIRECTORY, html=True))
