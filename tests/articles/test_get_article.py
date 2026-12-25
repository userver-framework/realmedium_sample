from http import HTTPStatus

import pytest

from endpoints import create_article
from endpoints import get_article
from endpoints import register_user
from models import Article
from models import Profile
from models import User
from utils import get_user_token
from validators import validate_article


@pytest.mark.parametrize(
    'tags', [[], ['cpp', 'userver']], ids=['no-tags', 'with-tags'],
)
async def test_get_article(service_client, tags):
    user = User()

    response = await register_user(service_client, user)
    assert response.status == HTTPStatus.OK

    user_token = get_user_token(response)

    article = Article(Profile(user), tags=tags)
    response = await create_article(service_client, article, user_token)
    assert response.status == HTTPStatus.OK

    await service_client.update_server_state()
    response = await get_article(service_client, article, user_token)
    assert response.status == HTTPStatus.OK
    assert validate_article(article, response)


async def test_get_unknown_article(service_client):
    user = User()

    response = await register_user(service_client, user)
    assert response.status == HTTPStatus.OK

    user_token = get_user_token(response)

    article = Article(Profile(user))
    await service_client.update_server_state()
    response = await get_article(service_client, article, user_token)
    assert response.status == HTTPStatus.NOT_FOUND


async def test_get_article_unauthorized(service_client):
    user = User()

    response = await register_user(service_client, user)
    assert response.status == HTTPStatus.OK

    user_token = get_user_token(response)

    article = Article(Profile(user))
    response = await create_article(service_client, article, user_token)
    assert response.status == HTTPStatus.OK

    await service_client.update_server_state()
    response = await get_article(service_client, article, None)
    assert response.status == HTTPStatus.OK
    assert validate_article(article, response)
