from http import HTTPStatus

import pytest

from models import User
from utils import model_dump
from utils import Routes


@pytest.mark.parametrize(
    'data',
    ['{"user":', '{"unrelated": {}}', '{"user": []}',
        '{"user": {"email": 42}}', '{"user": {}} []'],
    ids=['malformed-json', 'missing-envelope', 'wrong-envelope-type',
         'wrong-payload-field-type', 'trailing-json'],
)
async def test_login_rejects_invalid_json_body(service_client, data):
    response = await service_client.post(
        Routes.LOGIN, data=data, headers={'Content-Type': 'application/json'},
    )

    assert response.status == HTTPStatus.BAD_REQUEST
    assert response.headers['Content-Type'].startswith('application/json')
    assert response.json()['message'] == 'Invalid JSON body'


async def test_register_ignores_unknown_envelope_fields(service_client):
    user = User()
    body = {'metadata': {'values': [
        None, {'nested': True}]}, **model_dump(user)}

    response = await service_client.post(Routes.REGISTRATION, json=body)

    assert response.status == HTTPStatus.OK
    assert response.json()['user']['username'] == user.username


async def test_login_preserves_field_validation_error(service_client):
    response = await service_client.post(
        Routes.LOGIN, json={'user': {'password': 'secret'}},
    )

    assert response.status == HTTPStatus.UNPROCESSABLE_ENTITY
    assert response.json() == {'errors': {'email': ['Field is missing']}}
