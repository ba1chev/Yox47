FROM python:3.13-slim

# clang++ also makes the programs written in Yox47
RUN apt-get update \
    && apt-get install -y --no-install-recommends clang make \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /yox47

COPY src/srv/requirements.txt src/srv/
RUN pip install --no-cache-dir -r src/srv/requirements.txt

COPY Makefile ./
COPY src/lang src/lang
RUN make -j4 CXX=clang++

COPY src/srv src/srv
COPY src/ide src/ide

# the programs of the users must not have any rights
RUN useradd --no-create-home yox47

# a new volume takes its owner from here
RUN mkdir /files && chown yox47 /files
USER yox47

ENV PYTHONDONTWRITEBYTECODE=1
EXPOSE 8000
CMD ["uvicorn", "main:app", "--app-dir", "src/srv", "--host", "0.0.0.0", "--port", "8000"]
