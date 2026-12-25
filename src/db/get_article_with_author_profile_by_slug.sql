SELECT slug,
       title,
       description,
       body,
       tags,
       created_at,
       updated_at,
       favorited,
       favorites_count,
       author
FROM real_medium.get_article_with_author_profile_by_slug_v1($1, $2)
