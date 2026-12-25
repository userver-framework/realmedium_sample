from http import HTTPStatus

import pytest

from endpoints import register_user
from models import User
from utils import get_user_token
from utils import Routes


@pytest.mark.parametrize(
    'user, field, message',
    [
        ({'username': '', 'email': 'user@example.com', 'password': 'secret'},
         'body', 'Invalid input data'),
        ({'username': 'user', 'email': 'bad-email', 'password': 'secret'},
         'body', 'Invalid input data'),
        ({'username': 'user', 'email': 'user@example.com'},
         'password', 'Field is missing'),
        ({'username': 'user', 'email': 'user@example.com', 'password': None},
         'password', 'Field is missing'),
    ],
    ids=[
        'empty-username', 'invalid-email', 'missing-password', 'null-password',
    ],
)
async def test_register_rejects_invalid_fields(
        service_client, user, field, message,
):
    response = await service_client.post(
        Routes.REGISTRATION, json={'user': user},
    )

    assert response.status == HTTPStatus.UNPROCESSABLE_ENTITY
    assert response.json() == {'errors': {field: [message]}}


async def test_login_requires_email(service_client):
    response = await service_client.post(
        Routes.LOGIN, json={'user': {'password': 'secret'}},
    )

    assert response.status == HTTPStatus.UNPROCESSABLE_ENTITY
    assert response.json() == {'errors': {'email': ['Field is missing']}}


@pytest.fixture
async def auth_headers(service_client):
    response = await register_user(service_client, User())
    assert response.status == HTTPStatus.OK
    return {'Authorization': get_user_token(response)}


async def test_user_update_rejects_empty_password(
        service_client, auth_headers,
):
    response = await service_client.put(
        Routes.UPDATE_USER, json={'user': {'password': ''}},
        headers=auth_headers,
    )

    assert response.status == HTTPStatus.UNPROCESSABLE_ENTITY
    assert response.json() == {'errors': {'body': ['Invalid input data']}}


@pytest.mark.parametrize(
    'article, field, message',
    [
        ({'title': 'éé', 'description': 'description', 'body': 'some body'},
         'body', 'Invalid input data'),
        ({'title': 'title', 'description': 'description', 'body': 'some body',
          'tags': ['x']}, 'body', 'Invalid input data'),
        ({'title': 'title', 'description': 'description'},
         'body', 'Field is missing'),
    ],
    ids=['short-unicode-title', 'short-tag', 'missing-body'],
)
async def test_create_article_rejects_invalid_fields(
        service_client, auth_headers, article, field, message,
):
    response = await service_client.post(
        Routes.CREATE_ARTICLE, json={'article': article}, headers=auth_headers,
    )

    assert response.status == HTTPStatus.UNPROCESSABLE_ENTITY
    assert response.json() == {'errors': {field: [message]}}


async def test_article_update_rejects_short_body(service_client, auth_headers):
    response = await service_client.put(
        Routes.UPDATE_ARTICLE.format(slug='sample'),
        json={'article': {'body': 'body'}}, headers=auth_headers,
    )

    assert response.status == HTTPStatus.UNPROCESSABLE_ENTITY
    assert response.json() == {'errors': {'body': ['Invalid input data']}}


async def test_add_comment_rejects_empty_body(service_client, auth_headers):
    response = await service_client.post(
        Routes.ADD_COMMENT.format(slug='sample'),
        json={'comment': {'body': ''}}, headers=auth_headers,
    )

    assert response.status == HTTPStatus.UNPROCESSABLE_ENTITY
    assert response.json() == {'errors': {'body': ['Invalid input data']}}
